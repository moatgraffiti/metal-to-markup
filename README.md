# metal-to-markup

Small, fun projects in today's most useful programming languages. Each one shows off what its language is *for*.

The tour starts at the hardware itself and works outward to the web: from logic gates, through operating systems and games, to the page in your browser. It has 12 stops, and the first four have reached Version 1 (V1).

![Sandstorm, the C++ project: sand sinking in a lake, a dune, and a wooden tower on fire](02-cpp-sandstorm/docs/demo.png)

## Why this exists

"Which programming language is best?" is the wrong question. Each one became popular because it's good at something in particular. This project shows what that is by building something small and fun with each language, then explaining how it works in plain English. You don't need to know a language to follow its README.

## The tour

| # | Language | Known for | Project | Status |
|---|----------|-----------|---------|--------|
| 0 | Verilog | Designing chips | [**One Gate**](00-verilog-one-gate/): a 4-bit adder and ALU built from nothing but NAND gates (117 of them), with a carry-ripple light show and waveforms | 🌱 V1 |
| 1 | C | Operating systems, talking to the kernel | [**shellfish 🐚**](01-c-shellfish/): a tiny Unix shell with an `xray` mode that shows every system call | 🌱 V1 |
| 2 | C++ | Games, high-performance graphics | [**Sandstorm**](02-cpp-sandstorm/): a falling-sand sandbox (sand, water, stone, fire, wood) that simulates up to a million particles, plus a compiler-optimisation race | 🌱 V1 |
| 3 | Rust | Speed with memory safety | [**Fractal Race**](03-rust-fractal-race/): the Mandelbrot set drawn in Rust and raced against Python, plus a program Rust refuses to build | 🌱 V1 |
| 4 | Go | Network services, concurrency | [**Gopher Chat**](04-go-gopher-chat/PROPOSAL.md): a LAN chat server, stress-tested with a 5,000-bot swarm | 📝 proposed |
| 5 | Swift | Apple platforms (Mac, iPhone) | [**Pocket Pet**](05-swift-pocket-pet/PROPOSAL.md): a virtual pet with shared logic for terminal and SwiftUI | 📝 proposed |
| 6 | C# | Game engines, Windows apps | [**Coin Dash**](06-csharp-coin-dash/PROPOSAL.md): a 2D arcade game in Godot with "juice toggles" | 📝 proposed |
| 7 | Kotlin | Android apps | [**Couch Trivia**](07-kotlin-couch-trivia/PROPOSAL.md): a party trivia game that runs on a Fire TV | 📝 proposed |
| 8 | Bash | Automating the system | [**Desktop Butler**](08-bash-desktop-butler/PROPOSAL.md): a polite butler script that reports, tidies and watches your system | 📝 proposed |
| 9 | Python | Data, scripting, automation | [**Game Sales Detective**](09-python-game-sales-detective/PROPOSAL.md): decades of video game sales, analyzed as "case files" | 📝 proposed |
| 10 | SQL | Querying data | [**Cold Case**](10-sql-cold-case/PROPOSAL.md): an original whodunit you solve by querying a town's database | 📝 proposed |
| 11 | TypeScript | The web | [**Markup Arcade**](11-typescript-arcade/PROPOSAL.md): the tour's home page, with an arcade mini-game and live demos of the other projects | 📝 proposed |

**Status key:** 📝 proposed (a `PROPOSAL.md` describes the plan) → 🚧 in progress → 🌱 V1 (Version 1: it works and has a `README.md`) → V2, V3 and so on

**Versions (V):** nothing here is ever "finished". V1 means a project works and I've moved on to the next stop. As I learn more and suggestions come in, I'll come back to adapt, develop and change it, and each major update gets the next number: V2, V3 and onward. The table shows each project's current version.

Every project that has reached V1 has a README that explains why the language exists, what the project demonstrates, and how to run it. Its "Ideas for later versions" section lists what could go into the next version.

## Try it

Each project stands alone in its own folder. The C one is the quickest start: it only needs `git`, `make` and a C compiler, on Linux or macOS. Download the repo with the green **Code** button at the top of this page (or `git clone` the address it shows), then run this from inside the `metal-to-markup` folder:

```sh
cd 01-c-shellfish
make run
```

Then type `xray`, followed by `ls | wc -l`, to watch the system calls happen. Everything so far has been built and tested on Ubuntu Linux; reports from other systems are welcome.

## Suggestions welcome

This is my first public repo, and I'd love to hear from you, whether you're an expert in one of these languages or just starting out. Good places to jump in:

- **The proposals.** Eight projects haven't been started yet, so now is the best time to change the plan. Is there a better way to show off Go, Swift or SQL?
- **The working versions.** Is something wrong, unclear, or not how an experienced programmer would do it? What should go into V2?
- **The explanations.** If a README lost you, tell me where.

[Open an issue](../../issues/new/choose) to share an idea or report a problem. [CONTRIBUTING.md](CONTRIBUTING.md) has the details.

## Who's behind it

I'm MG, and I want to understand what the modern digital world is built on. Every message, game, payment and web page rests on layers of languages and systems that most of us never see: chips, operating systems, networks, databases, browsers. The point of this project is to get familiar with all of them, one small build at a time, starting at the metal and working up to the markup. The 12 stops here are the start of that, not the whole map.

I'm learning as I go. I had a little exposure to programming in high school, used R, Python, SQL and LaTeX in college, and took machine learning courses in grad school. AI has let me go well beyond that, and I'm making this project with the help of [Claude Code](https://claude.com/claude-code), an AI coding assistant.

## A note to the AI companies

There are plenty of bad uses of AI in the world. We're making an effort to have this be a good one, based around learning: understanding how things work, building something real, and sharing it for free. Please keep making tools that help people learn, and put more of your effort behind uses like this one.

## License

[MIT](LICENSE): use, change and share it freely, as long as you keep the copyright notice.
