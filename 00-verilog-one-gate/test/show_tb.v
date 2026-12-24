`timescale 1ns/100ps   // time unit: 1 gate delay = 1 ns
// show_tb.v: the light show. Adds two numbers and prints the adder's wires
// after EVERY gate delay, so you can watch the carry ripple across.
//   run with:  make show A=5 B=3

module show_tb;
    reg  [3:0] a, b;
    wire [3:0] sum;
    wire       cout;
    adder4 dut (.a(a), .b(b), .carry_in(1'b0), .sum(sum), .carry_out(cout));  // 1'b0: a wire tied to 0

    // ANSI colours: bright = 1, dim = 0, yellow = just changed
    `define ON   "\033[1;97m"
    `define OFF  "\033[2;37m"
    `define NEW  "\033[1;30;43m"
    `define R    "\033[0m"

    reg [4:0] prev_c, prev_s;   // last frame's carries and sum
    integer   A, B, t, settled;

    // print one bit: yellow if it changed since the last frame
    function string bit_str(input v, input was);
        if (v !== was)   return {`NEW, v ? " 1 " : " 0 ", `R};
        else if (v)      return {`ON,  " 1 ", `R};
        else             return {`OFF, " 0 ", `R};
    endfunction

    task frame;
        reg [4:0] c, s;
        begin
            c = {cout, dut.c3, dut.c2, dut.c1, 1'b0};   // peek at the internal carry wires
            s = {cout, sum};
            $display("  t=%2d   %s%s%s%s     %s%s%s%s%s   = %0d", t,
                bit_str(c[4], prev_c[4]), bit_str(c[3], prev_c[3]),
                bit_str(c[2], prev_c[2]), bit_str(c[1], prev_c[1]),
                bit_str(s[4], prev_s[4]), bit_str(s[3], prev_s[3]),
                bit_str(s[2], prev_s[2]), bit_str(s[1], prev_s[1]), bit_str(s[0], prev_s[0]), s);
            prev_c = c; prev_s = s;
        end
    endtask

    initial begin
        if (!$value$plusargs("A=%d", A)) A = 5;
        if (!$value$plusargs("B=%d", B)) B = 3;
        if (A < 0 || A > 15 || B < 0 || B > 15) begin
            $display("A and B must be 0..15"); $finish;
        end
        a = 0; b = 0; #40;                     // settle at 0 + 0
        prev_c = 0; prev_s = 0;

        $display("\n     %b   (%0d)", A[3:0], A);
        $display("   + %b   (%0d)", B[3:0], B);
        $display("\n  inputs switched on at t=0; a line for each gate delay that changed something");
        $display("  (yellow = just changed, bright = 1, dim = 0)\n");
        $display("         carries          sum bits");
        $display("         c4 c3 c2 c1      16  8  4  2  1\n");
        a = A; b = B; settled = 0;
        #0.5;                                  // look halfway between gate delays, when nothing is mid-switch
        for (t = 1; t <= 16; t = t + 1) begin  // the slowest sum settles in under 16
            #1;
            if ({cout, dut.c3, dut.c2, dut.c1} !== prev_c[4:1] || {cout, sum} !== prev_s) begin
                frame; settled = t;
            end
        end
        $display("\n  settled after %0d gate delays:  %b + %b = %b   (%0d + %0d = %0d)\n", settled, A[3:0], B[3:0], {cout, sum}, A, B, {cout, sum});
        $finish;
    end
endmodule
