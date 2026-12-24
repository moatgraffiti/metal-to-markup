`timescale 1ns/100ps   // time unit: 1 gate delay = 1 ns
// gate_tb.v: one testbench for every basic gate.
//
// The Makefile builds it once per gate, passing in:
//   GATE    the module to test (e.g. xor_gate)
//   EXPECT  the right answer, written with ordinary operators. That's
//           fine here: the testbench is the lab bench, not the chip.
//   ONE_INPUT  set for NOT, which only has input a

module gate_tb;
    reg  a, b;
    wire y;

`ifdef ONE_INPUT
    `GATE dut (.a(a), .y(y));
    localparam CASES = 2;
`else
    `GATE dut (.a(a), .b(b), .y(y));
    localparam CASES = 4;
`endif

    integer i, errors = 0;
    initial begin
        #0;   // let the gates register with the counter first
        $display("\n%s", `NAME);
`ifdef ONE_INPUT
        $display("  a | y");
        $display("  --+--");
`else
        $display("  a b | y");
        $display("  ----+--");
`endif
        for (i = 0; i < CASES; i = i + 1) begin
`ifdef ONE_INPUT
            a = i; b = 0;
            #10;
            $display("  %b | %b", a, y);
`else
            {a, b} = i;
            #10;   // enough time for signals to pass through every gate
            $display("  %b %b | %b", a, b, y);
`endif
            if (y !== (`EXPECT)) errors = errors + 1;
        end
        if (errors == 0) $display("  all %0d cases correct   cost: %0d NAND%s",
                                  CASES, nand_counter.n, nand_counter.n == 1 ? "" : "s");
        else             $display("  %0d WRONG", errors);
        $finish;
    end
endmodule
