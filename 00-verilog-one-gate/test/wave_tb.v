`timescale 1ns/100ps   // time unit: 1 gate delay = 1 ns
// wave_tb.v: records every wire of the 4-bit adder to a waveform file
// (build/wave.vcd) for GTKWave, while it works through a few sums.
//   make wave

module wave_tb;
    reg  [3:0] a, b;
    wire [3:0] sum;
    wire       carry_out;
    adder4 dut (.a(a), .b(b), .carry_in(1'b0), .sum(sum), .carry_out(carry_out));

    // Give the internal carry wires short names so they're easy to find
    wire c1 = dut.c1, c2 = dut.c2, c3 = dut.c3, c4 = carry_out;
    // ...and each sum bit its own name, labelled by its value (1s, 2s, 4s, 8s column)
    wire s1 = sum[0], s2 = sum[1], s4 = sum[2], s8 = sum[3];
    // The full answer as one 5-bit number
    wire [4:0] answer = {carry_out, sum};

    task add(input [3:0] x, y);
        begin a = x; b = y; #20; end
    endtask

    initial begin
        add(0, 0);                       // let the circuit settle first: until then
                                         // every wire is "unknown" (X, drawn in red)
        $dumpfile("build/wave.vcd");     // VCD = "value change dump", the standard waveform file
        $dumpvars(0, wave_tb);           // from now on, record every wire in the design
        add(0, 0);
        add(15, 1);     // the slowest sum: the carry ripples through every column
        add(0, 0);
        add(5, 3);
        add(0, 0);
        add(8, 8);      // only the top column adds: fast
        add(0, 0);
        $finish;
    end
endmodule
