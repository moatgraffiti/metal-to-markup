`timescale 1ns/100ps   // time unit: 1 gate delay = 1 ns
// nand_counter.v: keeps score of how many NAND gates a design uses.
// Not part of the hardware: every nand_gate adds 1 to `n` when the
// simulation starts, so a testbench can report the cost of a part.
module nand_counter;
    integer n;
    initial n = 0;
endmodule
