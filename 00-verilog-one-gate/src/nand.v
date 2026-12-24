`timescale 1ns/100ps   // time unit: 1 gate delay = 1 ns
// nand.v: the ONE gate.
//
// This is the only file in the whole project that is allowed to use a
// logic operator (& and ~). Everything else is built by wiring NANDs together.
//
//   a b | y
//   0 0 | 1
//   0 1 | 1
//   1 0 | 1
//   1 1 | 0    <- only "both on" gives 0
//
// "#1" means the output changes 1 time unit after the inputs do. Real gates
// take a tiny moment to switch, and later this delay lets us watch the
// carry ripple through the adder.

module nand_gate (
    input  wire a,
    input  wire b,
    output wire y
);
    assign #1 y = ~(a & b);

    // Bookkeeping only (not hardware): count this gate. "#0" waits until
    // the counter has been set to 0 first.
    initial #0 nand_counter.n = nand_counter.n + 1;
endmodule
