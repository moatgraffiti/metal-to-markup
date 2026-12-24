`timescale 1ns/100ps   // time unit: 1 gate delay = 1 ns
// alu_tb.v: every operation on every pair of 4-bit numbers (4 x 256 = 1024 cases),
// checking the result and both flags.

module alu_tb;
    reg  [3:0] a, b;
    reg  [1:0] op;
    wire [3:0] result;
    wire       carry, zero;
    alu4 dut (.a(a), .b(b), .op(op), .result(result), .carry(carry), .zero(zero));

    integer x, y, o, want, want_carry, errors, total = 0;
    reg [8*3:1] name [0:3];
    initial begin
        name[0] = "ADD"; name[1] = "SUB"; name[2] = "AND"; name[3] = "OR ";
        #0;
        $display("\n4-BIT ALU  (add, subtract, and, or + carry and zero flags)");
        for (o = 0; o < 4; o = o + 1) begin
            errors = 0;
            for (x = 0; x < 16; x = x + 1)
                for (y = 0; y < 16; y = y + 1) begin
                    a = x; b = y; op = o; #40;
                    case (o)
                        0: begin want = (x + y) % 16;      want_carry = (x + y > 15); end
                        1: begin want = (x - y + 16) % 16; want_carry = (x >= y);     end
                        2: begin want = x & y;             want_carry = carry;        end  // carry unused
                        3: begin want = x | y;             want_carry = carry;        end
                    endcase
                    if (result !== want || carry !== want_carry || zero !== (want == 0)) begin
                        errors = errors + 1;
                        if (errors <= 3) $display("  WRONG: %0d %s %0d gave %0d", x, name[o], y, result);
                    end
                end
            $display("  %s  %s", name[o], errors == 0 ? "all 256 cases correct" : "FAILED");
            total = total + errors;
        end
        if (total == 0) $display("  cost: %0d NANDs\n", nand_counter.n);
        $finish;
    end
endmodule
