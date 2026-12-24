`timescale 1ns/100ps   // time unit: 1 gate delay = 1 ns
// calc_tb.v: a calculator on top of the ALU that shows its working.
//   make calc A=7 OP=sub B=5

module calc_tb;
    reg  [3:0] a, b;
    reg  [1:0] op;
    wire [3:0] result;
    wire       carry, zero;
    alu4 dut (.a(a), .b(b), .op(op), .result(result), .carry(carry), .zero(zero));

    integer A, B, signed_r;
    reg [8*8:1] OPS;
    initial begin
        if (!$value$plusargs("A=%d", A)) A = 7;
        if (!$value$plusargs("B=%d", B)) B = 5;
        if (!$value$plusargs("OP=%s", OPS)) OPS = "sub";
        if (A < 0 || A > 15 || B < 0 || B > 15) begin $display("A and B must be 0..15"); $finish; end
        case (OPS)
            "add": op = 0;   "sub": op = 1;   "and": op = 2;   "or": op = 3;
            default: begin $display("OP must be add, sub, and or or"); $finish; end
        endcase
        a = A; b = B; #40;
        $display("");
        case (op)
        0: begin
            $display("  %0d + %0d", A, B);
            $display("       %b   (%0d)", a, A);
            $display("     + %b   (%0d)", b, B);
            $display("     -------");
            $display("     %b %b", carry, result);
            if (carry) $display("  the answer needs 5 bits but the ALU only has 4: carry flag ON,");
            if (carry) $display("  the 4-bit result wrapped around to %0d (an \"overflow\")", result);
            else       $display("  = %0d", result);
           end
        1: begin
            $display("  %0d - %0d   (no subtract circuit: flip %0d's bits and add 1)", A, B, B);
            $display("       %b   (%0d)", a, A);
            $display("     + %b   (%0d with every bit flipped)", dut.b_flipped, B);
            $display("     +    1   (fed in as the first carry)");
            $display("     -------");
            $display("     %b %b   (ignore the 5th bit)", carry, result);
            signed_r = result[3] ? result - 16 : result;
            if (result[3])
                $display("  = %b, which means %0d. In two's complement a leading 1 means negative:\n    1%b = -8 + %0d = %0d", result, signed_r, result[2:0], result[2:0], signed_r);
            else
                $display("  = %0d", result);
           end
        2: begin
            $display("  %0d AND %0d   (each column: 1 only if both are 1)", A, B);
            $display("       %b\n   AND %b\n     ------\n       %b   = %0d", a, b, result, result);
           end
        3: begin
            $display("  %0d OR %0d   (each column: 1 if either is 1)", A, B);
            $display("       %b\n    OR %b\n     ------\n       %b   = %0d", a, b, result, result);
           end
        endcase
        // the carry flag only means something for add and subtract
        if (op[1])              $display("\n  flags: zero=%b\n", zero);
        else if (op == 1 && zero) $display("\n  flags: carry=%b  zero=%b   (zero after subtracting: the numbers are EQUAL)\n", carry, zero);
        else                    $display("\n  flags: carry=%b  zero=%b\n", carry, zero);
        $finish;
    end
endmodule
