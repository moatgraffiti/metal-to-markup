# Proposal: One Gate, a computer's math built from nothing but NAND gates

**Status:** 🌱 V1 (Version 1). This was the original plan; see [README.md](README.md) for the current version. · **Part 0 of [metal-to-markup](../README.md)**, the metal itself

## Why Verilog?
Verilog is a **hardware description language**: instead of a program that runs *on* a chip, you write a description of the chip itself. Engineers at Apple, Nvidia, Intel and AMD use it (and its cousins SystemVerilog and VHDL) to design processors, and the same code can become a real chip or be loaded onto an FPGA, a reprogrammable chip. It's the lowest level of the tour: below machine code, below C, just wires and gates switching between 1 and 0.

## The big idea: one gate is enough
A **NAND** gate ("not and") outputs 0 only when both inputs are 1. That's the only building block we allow ourselves. Every other piece is built from NANDs, layer by layer:

```
NAND ──► NOT ──► AND ──► OR ──► XOR
                   │
                   ▼
   half adder ──► full adder ──► 4-bit adder ──► tiny ALU (add, subtract, AND, OR)
```

By the end, a pile of identical NAND gates can do arithmetic. That's what every CPU is underneath.

## The project
- `nand.v`: the one primitive, the only place a logic operator appears
- `gates.v`, `adders.v`, `alu.v`: each part built only from the parts below it
- A **testbench** for every part that tries all inputs, prints the truth table, and checks the answers
- A gate counter: how many NANDs it took (NOT = 1, XOR = 4, full adder = 9, 4-bit adder = 36…)

## The fun twist: watch the bits ripple
1. **Terminal light show:** type two numbers, e.g. `5 + 3`, and watch them in binary (`0101 + 0011`) as the carry ripples from bit to bit, with each gate's 1s and 0s lighting up until the answer `1000` appears.
2. **Real waveforms:** open the simulation in GTKWave, the tool chip designers use, and see every wire switch over time, including the tiny delay as the carry travels through the gates.

## What it shows off
- How binary logic actually computes: truth tables, carries, two's complement for subtraction
- Thinking in hardware: everything happens in parallel, wires instead of variables
- Modules, wires and testbenches in Verilog
- Simulation and waveform debugging, the daily work of a chip designer

## Tools needed
- Icarus Verilog, a free Verilog simulator (`sudo apt install iverilog`)
- GTKWave, the waveform viewer (`sudo apt install gtkwave`)

## Later ideas
- Add memory (a flip-flop, also built from NANDs) and a clock, then a tiny 4-bit CPU that runs a hand-written program
- Load it onto a cheap FPGA board and blink real LEDs
- Link to project 1: compile a C one-liner and show the CPU instructions it turns into

## Open questions before going public
- **Originality:** the "build everything from NAND" idea is famously taught by the *Nand to Tetris* course (*The Elements of Computing Systems*). This project uses its own design, code and text in real Verilog rather than that course's HDL or materials. A short "inspired by" credit in the README is a nice touch.
