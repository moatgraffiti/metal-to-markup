`timescale 1ns/100ps   // time unit: 1 gate delay = 1 ns
// alu.v: a 4-bit ALU (Arithmetic Logic Unit), the calculator inside a CPU.
// Built only from the parts below it, so still only NANDs.
//
//   op | does
//   00 | ADD  a + b
//   01 | SUB  a - b
//   10 | AND  a & b   (bit by bit)
//   11 | OR   a | b   (bit by bit)
//
// Flags (extra outputs a CPU uses to make decisions):
//   carry  ADD: the answer didn't fit in 4 bits.  SUB: 1 means a >= b (no borrow).
//   zero   the result is 0000. After a SUB, zero = 1 means a == b. That's how
//          a computer checks "if (x == y)": subtract and look at this one wire.

// 2-to-1 MULTIPLEXER: a switch that passes `d0` when sel = 0, `d1` when sel = 1.
//                                                  cost: 4 NANDs
module mux2 (input wire d0, d1, sel, output wire y);
    wire not_sel, pick0, pick1;
    not_gate  n1 (.a(sel), .y(not_sel));
    nand_gate n2 (.a(d0), .b(not_sel), .y(pick0));   // "d0, if sel is 0"
    nand_gate n3 (.a(d1), .b(sel),     .y(pick1));   // "d1, if sel is 1"
    nand_gate n4 (.a(pick0), .b(pick1), .y(y));      // whichever one was picked
endmodule

module alu4 (
    input  wire [3:0] a, b,
    input  wire [1:0] op,
    output wire [3:0] result,
    output wire       carry, zero
);
    // ---- SUBTRACTION, the two's complement trick ----
    // a - b is the same as a + (flip all of b's bits) + 1.
    // So there's no subtract circuit: when op = 01 we flip b with XOR gates
    // (x XOR 1 = flipped, x XOR 0 = unchanged) and feed a 1 into the carry.
    wire subtract, not_op1;
    not_gate nop (.a(op[1]), .y(not_op1));
    and_gate sub (.a(not_op1), .b(op[0]), .y(subtract));   // op == 01

    wire [3:0] b_flipped, sum;
    genvar i;
    generate for (i = 0; i < 4; i = i + 1) begin : bits   // "generate" = stamp out 4 copies
        xor_gate flip (.a(b[i]), .b(subtract), .y(b_flipped[i]));
    end endgenerate

    adder4 add (.a(a), .b(b_flipped), .carry_in(subtract), .sum(sum), .carry_out(carry));

    // ---- LOGIC: bit-by-bit AND and OR ----
    wire [3:0] and_bits, or_bits, logic_bits;
    generate for (i = 0; i < 4; i = i + 1) begin : logic_ops
        and_gate g_and (.a(a[i]), .b(b[i]), .y(and_bits[i]));
        or_gate  g_or  (.a(a[i]), .b(b[i]), .y(or_bits[i]));
        // pick the answer: op[0] chooses AND/OR, op[1] chooses math/logic
        mux2 pick_logic (.d0(and_bits[i]), .d1(or_bits[i]),    .sel(op[0]), .y(logic_bits[i]));
        mux2 pick_final (.d0(sum[i]),      .d1(logic_bits[i]), .sel(op[1]), .y(result[i]));
    end endgenerate

    // ---- ZERO FLAG: "are all result bits 0?" = NOT (r0 OR r1 OR r2 OR r3) ----
    wire any01, any23, any;
    or_gate  z1 (.a(result[0]), .b(result[1]), .y(any01));
    or_gate  z2 (.a(result[2]), .b(result[3]), .y(any23));
    or_gate  z3 (.a(any01), .b(any23), .y(any));
    not_gate z4 (.a(any), .y(zero));
endmodule
