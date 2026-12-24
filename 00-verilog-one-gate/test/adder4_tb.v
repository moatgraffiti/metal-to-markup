`timescale 1ns/100ps   // time unit: 1 gate delay = 1 ns
// adder4_tb.v: tries ALL 256 pairs (0..15 + 0..15), checks every answer,
// and measures how long the slowest one takes to settle.

module adder4_tb;
    reg  [3:0] a, b;
    wire [3:0] sum;
    wire       cout;
    adder4 dut (.a(a), .b(b), .carry_in(1'b0), .sum(sum), .carry_out(cout));  // 1'b0: a wire tied to 0

    // remember the last moment any output wire changed
    time last_change;
    always @(sum or cout) last_change = $time;

    integer i, j, errors = 0, worst = 0, worst_a = 0, worst_b = 0;
    time start;
    initial begin
        #0;
        for (i = 0; i < 16; i = i + 1)
            for (j = 0; j < 16; j = j + 1) begin
                a = 0; b = 0; #40;                 // start each case from 0 + 0
                start = $time; last_change = $time;
                a = i; b = j; #40;                 // plenty of time to settle
                if ({cout, sum} !== i + j) begin
                    errors = errors + 1;
                    $display("  WRONG: %0d + %0d gave %0d", i, j, {cout, sum});
                end
                if (last_change - start > worst) begin
                    worst = last_change - start; worst_a = i; worst_b = j;
                end
            end
        $display("\n4-BIT ADDER  (0..15 + 0..15)");
        if (errors == 0) $display("  all 256 cases correct   cost: %0d NANDs", nand_counter.n);
        else             $display("  %0d WRONG", errors);
        $display("  slowest: %0d + %0d took %0d gate delays to settle\n", worst_a, worst_b, worst);
        $finish;
    end
endmodule
