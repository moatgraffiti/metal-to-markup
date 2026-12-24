`timescale 1ns/100ps   // time unit: 1 gate delay = 1 ns
// nand_tb.v: a testbench for the NAND gate.
//
// A testbench is not hardware. It's a little lab bench around the chip:
// it sets the input wires, waits, and checks what comes out.

module nand_tb;
    reg  a, b;   // "reg": the testbench drives these inputs
    wire y;      // "wire": the gate drives this output

    nand_gate dut (.a(a), .b(b), .y(y));   // dut = "device under test"

    integer i, errors = 0;
    initial begin
        $display("\nNAND gate");
        $display("  a b | y");
        $display("  ----+--");
        for (i = 0; i < 4; i = i + 1) begin
            {a, b} = i;          // 0..3 in binary: 00, 01, 10, 11
            #2;                  // wait for the gate to switch
            $display("  %b %b | %b", a, b, y);
            if (y !== ~(a & b)) errors = errors + 1;
        end
        if (errors == 0) $display("  all 4 cases correct\n");
        else             $display("  %0d WRONG\n", errors);
        $finish;
    end
endmodule
