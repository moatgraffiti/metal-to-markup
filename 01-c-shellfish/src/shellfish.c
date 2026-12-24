/*
 * shellfish 🐚 — a tiny Unix shell written in C.
 *
 * A shell is a small program, but it sits right on top of the operating
 * system: it asks the kernel to create processes (fork), swap in new
 * programs (execvp), wire them together (pipe, dup2) and wait for them
 * (waitpid). Turn on `xray` to watch every one of those calls happen.
 */
#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <stdarg.h>
#include <signal.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#define MAX_ARGS   64
#define MAX_STAGES 16
#define HISTORY    20

/* ANSI colours */
#define C_RESET "\033[0m"
#define C_DIM   "\033[2m"
#define C_CYAN  "\033[36m"
#define C_PINK  "\033[95m"
#define C_RED   "\033[31m"

static bool xray = false;
static char *history[HISTORY];
static int history_count = 0;

/* One program in a pipeline, e.g. `grep foo < in.txt` */
typedef struct {
    char *argv[MAX_ARGS];
    char *in_file;   /* < file  */
    char *out_file;  /* > file  */
    bool append;     /* >> file */
} Stage;

/* Print a line describing a system call, but only in xray mode. */
static void trace(const char *fmt, ...) __attribute__((format(printf, 1, 2)));
static void trace(const char *fmt, ...) {
    if (!xray) return;
    va_list ap;
    va_start(ap, fmt);
    fprintf(stderr, C_PINK "  [xray pid %d] " C_RESET C_DIM, getpid());
    vfprintf(stderr, fmt, ap);
    fprintf(stderr, C_RESET "\n");
    va_end(ap);
}

static void remember(const char *line) {
    if (history_count == HISTORY) {
        free(history[0]);
        memmove(history, history + 1, sizeof(char *) * (HISTORY - 1));
        history_count--;
    }
    history[history_count++] = strdup(line);
}

/*
 * Split a line into pipeline stages. Tokens are separated by whitespace;
 * '|', '<', '>' and '>>' are operators. Simple quoting with "..." or '...'
 * is supported. Tokens point into `line`, which we modify in place.
 */
static int parse(char *line, Stage *stages) {
    int n = 0, argc = 0;
    memset(&stages[0], 0, sizeof(Stage));
    char *p = line;
    enum { WORD, IN, OUT } expect = WORD;

    while (*p) {
        while (*p == ' ' || *p == '\t' || *p == '\n') *p++ = '\0';
        if (!*p) break;

        if (*p == '|') {
            *p++ = '\0';
            if (argc == 0 || ++n == MAX_STAGES) return -1;
            argc = 0;
            memset(&stages[n], 0, sizeof(Stage));
            continue;
        }
        if (*p == '<') { *p++ = '\0'; expect = IN; continue; }
        if (*p == '>') {
            *p++ = '\0';
            if (*p == '>') { *p++ = '\0'; stages[n].append = true; }
            expect = OUT;
            continue;
        }

        char *tok = p;
        if (*p == '"' || *p == '\'') {
            char q = *p++;
            tok = p;
            while (*p && *p != q) p++;
            if (*p) *p++ = '\0';
        } else {
            while (*p && !strchr(" \t\n|<>", *p)) p++;
        }

        if (expect == IN)       stages[n].in_file = tok;
        else if (expect == OUT) stages[n].out_file = tok;
        else if (argc < MAX_ARGS - 1) stages[n].argv[argc++] = tok;
        expect = WORD;

        /* terminate the token unless the next char is an operator we still need */
        if (*p && !strchr("|<>", *p)) *p++ = '\0';
    }
    if (argc == 0 && n == 0 && !stages[0].argv[0]) return 0;
    if (argc == 0) return -1;
    return n + 1;
}

/* ---------- built-in commands (run inside the shell itself) ---------- */

static void help(void) {
    puts(C_CYAN "shellfish 🐚 built-ins" C_RESET);
    puts("  cd [dir]     change directory (must be built in: a child can't move its parent)");
    puts("  xray         toggle system-call tracing");
    puts("  history      show recent commands");
    puts("  help         this text");
    puts("  exit         leave");
    puts("Also: pipes (a | b), redirects (< in, > out, >> append), quotes.");
}

/* Returns true if the command was a built-in (and has been handled). */
static bool builtin(Stage *s, int stages) {
    char *cmd = s->argv[0];
    if (stages != 1) return false;

    if (!strcmp(cmd, "exit")) {
        puts("bye! 🐚");
        exit(0);
    }
    if (!strcmp(cmd, "cd")) {
        const char *dir = s->argv[1] ? s->argv[1] : getenv("HOME");
        trace("chdir(\"%s\")", dir);
        if (chdir(dir) != 0) perror("cd");
        return true;
    }
    if (!strcmp(cmd, "xray")) {
        xray = !xray;
        printf("xray %s\n", xray ? C_PINK "ON — watch the kernel work" C_RESET : "off");
        return true;
    }
    if (!strcmp(cmd, "history")) {
        for (int i = 0; i < history_count; i++) printf("%3d  %s\n", i + 1, history[i]);
        return true;
    }
    if (!strcmp(cmd, "help")) { help(); return true; }
    return false;
}

/* ---------- running external programs ---------- */

/* In the child: hook up stdin/stdout to files or pipes, then become the program. */
static void child(Stage *s, int in_fd, int out_fd) {
    signal(SIGINT, SIG_DFL);  /* Ctrl-C should stop the child, not the shell */

    if (s->in_file) {
        in_fd = open(s->in_file, O_RDONLY);
        trace("open(\"%s\", O_RDONLY) = %d", s->in_file, in_fd);
        if (in_fd < 0) { perror(s->in_file); _exit(1); }
    }
    if (s->out_file) {
        int flags = O_WRONLY | O_CREAT | (s->append ? O_APPEND : O_TRUNC);
        out_fd = open(s->out_file, flags, 0644);
        trace("open(\"%s\", %s) = %d", s->out_file, s->append ? "O_APPEND" : "O_TRUNC", out_fd);
        if (out_fd < 0) { perror(s->out_file); _exit(1); }
    }
    if (in_fd != STDIN_FILENO) {
        trace("dup2(%d, 0)   stdin now reads from fd %d", in_fd, in_fd);
        dup2(in_fd, STDIN_FILENO);
        close(in_fd);
    }
    if (out_fd != STDOUT_FILENO) {
        trace("dup2(%d, 1)   stdout now writes to fd %d", out_fd, out_fd);
        dup2(out_fd, STDOUT_FILENO);
        close(out_fd);
    }
    trace("execvp(\"%s\")  replacing this process with the program", s->argv[0]);
    execvp(s->argv[0], s->argv);
    fprintf(stderr, C_RED "shellfish: %s: %s" C_RESET "\n", s->argv[0], strerror(errno));
    _exit(127);
}

static void run(Stage *stages, int n) {
    pid_t pids[MAX_STAGES];
    int in_fd = STDIN_FILENO;

    for (int i = 0; i < n; i++) {
        int fds[2] = { -1, STDOUT_FILENO };
        if (i < n - 1) {
            if (pipe(fds) != 0) { perror("pipe"); return; }
            trace("pipe() = [read %d, write %d]", fds[0], fds[1]);
        }

        fflush(stdout);  /* or buffered text gets copied into the child too */
        pid_t pid = fork();
        if (pid < 0) { perror("fork"); return; }
        if (pid == 0) {
            if (fds[0] >= 0) close(fds[0]);  /* child doesn't read its own output */
            child(&stages[i], in_fd, fds[1]);
        }
        trace("fork() = %d   child will run \"%s\"", pid, stages[i].argv[0]);
        pids[i] = pid;

        /* parent: close ends it no longer needs, pass the read end on */
        if (in_fd != STDIN_FILENO) close(in_fd);
        if (fds[1] != STDOUT_FILENO) close(fds[1]);
        in_fd = fds[0];
    }

    for (int i = 0; i < n; i++) {
        int status;
        waitpid(pids[i], &status, 0);
        if (WIFEXITED(status))
            trace("waitpid(%d)  exited with status %d", pids[i], WEXITSTATUS(status));
        else if (WIFSIGNALED(status))
            trace("waitpid(%d)  killed by signal %d", pids[i], WTERMSIG(status));
    }
}

static void prompt(void) {
    char cwd[PATH_MAX];
    const char *home = getenv("HOME");
    if (!getcwd(cwd, sizeof cwd)) strcpy(cwd, "?");
    const char *shown = cwd;
    char buf[PATH_MAX + 2];
    if (home && !strncmp(cwd, home, strlen(home))) {
        snprintf(buf, sizeof buf, "~%s", cwd + strlen(home));
        shown = buf;
    }
    printf(C_CYAN "%s" C_RESET " %s🐚 " C_RESET, shown, xray ? C_PINK : "");
    fflush(stdout);
}

int main(void) {
    signal(SIGINT, SIG_IGN);  /* Ctrl-C at the prompt shouldn't kill the shell */
    if (isatty(STDIN_FILENO))
        puts(C_CYAN "shellfish 🐚" C_RESET " — a tiny shell in C. Type " C_PINK "help" C_RESET
             ", or " C_PINK "xray" C_RESET " to watch the system calls.");

    char *line = NULL;
    size_t cap = 0;
    Stage stages[MAX_STAGES];

    for (;;) {
        if (isatty(STDIN_FILENO)) prompt();
        if (getline(&line, &cap, stdin) < 0) { putchar('\n'); break; }
        if (line[0] == '\n') continue;

        line[strcspn(line, "\n")] = '\0';
        remember(line);

        int n = parse(line, stages);
        if (n < 0) { fprintf(stderr, C_RED "shellfish: syntax error" C_RESET "\n"); continue; }
        if (n == 0) continue;
        if (!builtin(&stages[0], n)) run(stages, n);
    }
    free(line);
    return 0;
}
