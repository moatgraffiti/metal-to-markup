`timescale 1ns/100ps   // time unit: 1 gate delay = 1 ns
// adder4.v: adds two 4-bit numbers (0..15 each), built from 4 full adders.
//
// Exactly like adding on paper: start at the rightmost column (bit 0),
// and each column's carry feeds into the next column to the left.
//
//      a3 b3      a2 b2      a1 b1      a0 b0
//       │  │       │  │       │  │       │  │
//     ┌─┴──┴─┐   ┌─┴──┴─┐   ┌─┴──┴─┐   ┌─┴──┴─┐
//  c4─┤  FA3 ├c3─┤  FA2 ├c2─┤  FA1 ├c1─┤  FA0 ├─carry_in
//     └──┬───┘   └──┬───┘   └──┬───┘   └──┬───┘
//        s3         s2         s1         s0
//
// The carry has to travel ("ripple") through every column one after
// another, which is why this design is called a RIPPLE-CARRY adder.
//                                                  cost: 4 x 9 = 36 NANDs

module adder4 (
    input  wire [3:0] a,      // [3:0] = a bundle of 4 wires, a[3] is the left bit
    input  wire [3:0] b,
    input  wire       carry_in, // carry into the first column (0 for plain adding)
    output wire [3:0] sum,
    output wire       carry_out
);
    wire c1, c2, c3;          // the carries between columns

    full_adder_lean fa0 (.a(a[0]), .b(b[0]), .carry_in(carry_in), .sum(sum[0]), .carry_out(c1));
    full_adder_lean fa1 (.a(a[1]), .b(b[1]), .carry_in(c1),   .sum(sum[1]), .carry_out(c2));
    full_adder_lean fa2 (.a(a[2]), .b(b[2]), .carry_in(c2),   .sum(sum[2]), .carry_out(c3));
    full_adder_lean fa3 (.a(a[3]), .b(b[3]), .carry_in(c3),   .sum(sum[3]), .carry_out(carry_out));
endmodule
