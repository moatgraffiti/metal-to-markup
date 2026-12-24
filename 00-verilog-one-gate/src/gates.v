`timescale 1ns/100ps   // time unit: 1 gate delay = 1 ns
// gates.v: the basic logic gates, built ONLY from NAND gates.
// No & | ^ ~ allowed here: just NANDs and the wires between them.

// NOT: tie both NAND inputs together.
//   1 NAND 1 = 0,  0 NAND 0 = 1          cost: 1 NAND
module not_gate (input wire a, output wire y);
    nand_gate n1 (.a(a), .b(a), .y(y));
endmodule

// AND: a NAND gives "not and", so flip it back with a NOT.
//                                         cost: 2 NANDs
module and_gate (input wire a, input wire b, output wire y);
    wire nand_out;
    nand_gate n1 (.a(a), .b(b), .y(nand_out));
    not_gate  n2 (.a(nand_out), .y(y));
endmodule

// OR: "a or b" is the same as "not (not a and not b)"
// (De Morgan's law). Flip both inputs, then NAND them.
//                                         cost: 3 NANDs
module or_gate (input wire a, input wire b, output wire y);
    wire not_a, not_b;
    not_gate  n1 (.a(a), .y(not_a));
    not_gate  n2 (.a(b), .y(not_b));
    nand_gate n3 (.a(not_a), .b(not_b), .y(y));
endmodule

// XOR: 1 when the inputs DIFFER. The classic 4-NAND trick:
// one shared NAND in the middle feeds two side NANDs, and a
// last NAND combines them.
//
//   a ──┬────────[n2]──┐
//       └─[n1]─┬─┘      [n4]── y
//   b ──┬──────┘─[n3]──┘
//       └────────┘                        cost: 4 NANDs
module xor_gate (input wire a, input wire b, output wire y);
    wire m, left, right;
    nand_gate n1 (.a(a),    .b(b),     .y(m));
    nand_gate n2 (.a(a),    .b(m),     .y(left));
    nand_gate n3 (.a(b),    .b(m),     .y(right));
    nand_gate n4 (.a(left), .b(right), .y(y));
endmodule
