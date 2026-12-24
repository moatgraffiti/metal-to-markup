`timescale 1ns/100ps   // time unit: 1 gate delay = 1 ns
// adder_tb.v: tests the 1-bit adders. Built once per adder by the Makefile:
//   ADDER  the module to test
//   FULL   set for full adders (they have a third input, carry_in)

module adder_tb;
    reg  a, b, cin;
    wire sum, carry;

`ifdef FULL
    `ADDER dut (.a(a), .b(b), .carry_in(cin), .sum(sum), .carry_out(carry));
    localparam CASES = 8;
`else
    `ADDER dut (.a(a), .b(b), .sum(sum), .carry(carry));
    localparam CASES = 4;
`endif

    integer i, total, errors = 0;
    initial begin
        #0;
        $display("\n%s", `NAME);
`ifdef FULL
        $display("  a b in | carry sum |");
        $display("  -------+-----------+---------------");
`else
        $display("  a b | carry sum |");
        $display("  ----+-----------+------------");
`endif
        for (i = 0; i < CASES; i = i + 1) begin
`ifdef FULL
            {a, b, cin} = i;
`else
            {a, b} = i; cin = 0;
`endif
            #20;
            total = a + b + cin;   // an integer is 32 bits wide, so 1+1 doesn't overflow to 0
`ifdef FULL
            $display("  %b %b  %b |   %b    %b  | %0d+%0d+%0d = %0d", a, b, cin, carry, sum,
                     a, b, cin, total);
`else
            $display("  %b %b |   %b    %b  | %0d+%0d = %0d", a, b, carry, sum, a, b, total);
`endif
            // the two output wires, read together as a 2-digit binary number,
            // must equal the real sum
            if ({carry, sum} !== total) errors = errors + 1;
        end
        if (errors == 0) $display("  all %0d cases correct   cost: %0d NANDs", CASES, nand_counter.n);
        else             $display("  %0d WRONG", errors);
        $finish;
    end
endmodule
