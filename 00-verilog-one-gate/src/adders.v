`timescale 1ns/100ps   // time unit: 1 gate delay = 1 ns
// adders.v: adding binary digits, built only from the gates in gates.v
// (and therefore only from NANDs).
//
// Adding two bits has only four cases:
//   0 + 0 = 0      sum 0, carry 0
//   0 + 1 = 1      sum 1, carry 0
//   1 + 0 = 1      sum 1, carry 0
//   1 + 1 = 10     sum 0, carry 1   <- "write 0, carry the 1"
//
// Look at the columns: sum is 1 when the bits DIFFER (XOR),
// carry is 1 when BOTH are 1 (AND).

// HALF ADDER: adds two bits.                       cost: 4 + 2 = 6 NANDs
module half_adder (
    input  wire a, b,
    output wire sum, carry
);
    xor_gate x1 (.a(a), .b(b), .y(sum));
    and_gate a1 (.a(a), .b(b), .y(carry));
endmodule

// FULL ADDER: adds two bits PLUS a carry coming in from the column to the
// right, just like adding by hand. That's what lets us chain them into
// bigger numbers.
//
// Step 1: add a + b            (first half adder)
// Step 2: add the carry-in     (second half adder)
// Step 3: if EITHER step carried, carry out (OR). Both can't carry at once.
//                                                  cost: 6 + 6 + 3 = 15 NANDs
module full_adder (
    input  wire a, b, carry_in,
    output wire sum, carry_out
);
    wire s1, c1, c2;
    half_adder h1 (.a(a),  .b(b),        .sum(s1),  .carry(c1));
    half_adder h2 (.a(s1), .b(carry_in), .sum(sum), .carry(c2));
    or_gate    o1 (.a(c1), .b(c2),       .y(carry_out));
endmodule

// FULL ADDER, the chip designer's version: same answers, fewer gates.
// Building from ready-made gates wastes NANDs: e.g. an AND ends with a NOT,
// and the OR that follows starts by NOT-ing it again. Two NOTs in a row cancel
// out, so here every NAND is placed by hand and shared where possible.
//                                                  cost: 9 NANDs
module full_adder_lean (
    input  wire a, b, carry_in,
    output wire sum, carry_out
);
    wire n1, n2, n3, ab_xor, n5, n6, n7;
    // a XOR b, keeping n1 = NAND(a, b) to reuse for the carry
    nand_gate g1 (.a(a),      .b(b),        .y(n1));
    nand_gate g2 (.a(a),      .b(n1),       .y(n2));
    nand_gate g3 (.a(b),      .b(n1),       .y(n3));
    nand_gate g4 (.a(n2),     .b(n3),       .y(ab_xor));
    // (a XOR b) XOR carry_in, keeping n5 for the carry
    nand_gate g5 (.a(ab_xor), .b(carry_in), .y(n5));
    nand_gate g6 (.a(ab_xor), .b(n5),       .y(n6));
    nand_gate g7 (.a(carry_in), .b(n5),     .y(n7));
    nand_gate g8 (.a(n6),     .b(n7),       .y(sum));
    // carry out = (a AND b) OR (carry_in AND (a XOR b)) = NAND(n1, n5)
    nand_gate g9 (.a(n1),     .b(n5),       .y(carry_out));
endmodule
