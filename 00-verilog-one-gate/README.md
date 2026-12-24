# One Gate: a computer's math built from nothing but NAND gates

**Part 0 of [metal-to-markup](../README.md)**, a tour of today's most useful programming languages, from the hardware itself out to the web.

## Why Verilog?

Verilog is a **hardware description language**. Instead of writing a program that runs *on* a chip, you describe the chip itself: its gates and the wires between them. Engineers at Apple, Nvidia, Intel and AMD design processors this way, and the same code can be turned into a real chip or loaded onto an FPGA (a reprogrammable chip).

This is the lowest level of the tour: below machine code, below C, just wires switching between 1 and 0.

## The idea: one gate is enough

A **NAND** gate ("not and") answers one question: *"is it not the case that both inputs are on?"* It outputs 0 only when both inputs are 1.

| a | b | NAND |
|---|---|---|
| 0 | 0 | 1 |
| 0 | 1 | 1 |
| 1 | 0 | 1 |
| 1 | 1 | **0** |

NAND is **universal**: every other kind of logic can be built from it. So that's the rule of this project. `src/nand.v` is the only file allowed to use a logic operator. Every other part is made by wiring NANDs together, layer by layer, until a pile of identical gates can add, subtract and make decisions.

```
NAND ──► NOT, AND, OR, XOR ──► half adder ──► full adder ──► 4-bit adder ──► ALU
```

## What it took

Every part counts its own NAND gates when the simulation starts:

| Part | Built from | NANDs | What it does |
|---|---|---:|---|
| **NOT** | one NAND, both inputs tied together | 1 | flips a bit |
| **AND** | NAND + NOT | 2 | 1 if both are 1 |
| **OR** | NOT both inputs, then NAND (De Morgan's law) | 3 | 1 if either is 1 |
| **XOR** | the classic 4-NAND pattern | 4 | 1 if they differ |
| **Multiplexer** | NOT + 3 NANDs | 4 | a switch: picks one of two inputs |
| **Half adder** | XOR (sum) + AND (carry) | 6 | adds two bits |
| **Full adder** | two half adders + OR | 15 | adds two bits plus a carry in |
| **Full adder, lean** | hand-placed, shared NANDs | **9** | the same job, 40% fewer gates |
| **4-bit adder** | four lean full adders in a chain | 36 | adds 0–15 + 0–15 |
| **4-bit ALU** | adder + XORs + AND/OR + multiplexers + zero flag | **117** | add, subtract, AND, OR, with carry and zero flags |

The two full adders are a small lesson in chip design. Building from ready-made gates wastes NANDs: an AND ends by flipping its answer, and the OR after it starts by flipping it back. Placing each NAND by hand gives the same answers with 9 gates instead of 15. Smaller means cheaper, faster and cooler.

## Highlights

### Adding is two questions
In binary, 1 + 1 = **10** ("write 0, carry 1"). The sum digit is 1 when the bits **differ** (XOR), and the carry is 1 when **both** are 1 (AND). Chain those columns together and you can add numbers of any size.

### Subtracting without a subtract circuit
The ALU subtracts using **two's complement**: `a − b = a + (b with every bit flipped) + 1`. XOR gates flip the bits, and the `+ 1` goes in through the adder's carry input, so subtraction reuses the same adder. Negative numbers fall out for free:

```
$ make calc A=3 OP=sub B=5
  3 - 5   (no subtract circuit: flip 5's bits and add 1)
       0011   (3)
     + 1010   (5 with every bit flipped)
     +    1   (fed in as the first carry)
     -------
     0 1110   (ignore the 5th bit)
  = 1110, which means -2. In two's complement a leading 1 means negative:
    1110 = -8 + 6 = -2
```

### How a computer checks `if (x == y)`
It subtracts and looks at one wire, the **zero flag**:

```
$ make calc A=9 OP=sub B=9
  ...
  flags: carry=1  zero=1   (zero after subtracting: the numbers are EQUAL)
```

### Watching the carry ripple
Every NAND takes 1 ns to switch, so a carry has to travel from column to column like a row of dominoes. `make show` prints the wires after every gate delay (in colour, animated in the terminal):

```
$ make show A=15 B=1
         carries          sum bits
         c4 c3 c2 c1      16  8  4  2  1

  t= 2    0  0  0  1       0  0  0  0  0    = 0
  t= 4    0  0  1  1       0  1  1  1  1    = 15
  t= 5    0  0  1  1       0  1  1  0  0    = 12
  t= 6    0  1  1  1       0  1  1  0  0    = 12
  t= 7    0  1  1  1       0  1  0  0  0    = 8
  t= 8    1  1  1  1       1  1  0  0  0    = 24
  t= 9    1  1  1  1       1  0  0  0  0    = 16

  settled after 9 gate delays:  1111 + 0001 = 10000   (15 + 1 = 16)
```

Two things to notice:

1. **The ripple:** the carries switch on right to left, `c1 → c2 → c3 → c4`, each waiting for the one before it.
2. **Glitches:** the output passes through *wrong* answers (15, 12, 8, 24) before settling on 16. Real chips do this too. It's why computers have a **clock**: the CPU waits for the next tick before reading a result, so every adder has time to settle. A chip's top speed is limited partly by its slowest chain of gates.

### The same thing as a chip designer sees it
`make wave` records every wire and opens it in **GTKWave**, the standard waveform viewer:

![GTKWave showing the carry ripple during 15 + 1, 5 + 3 and 8 + 8](docs/waveform.png)

Each row is a wire (low = 0, high = 1), with time running left to right. During 15 + 1 (from 40 ns) the carries **c1 → c4 rise like a staircase**. The short spikes on the sum bits are the glitches. In 8 + 8 (from 120 ns) only the top column adds, so there's no staircase and it settles much sooner. That difference is why real CPUs use faster *carry-lookahead* adders.

## Run it

Needs [Icarus Verilog](https://steveicarus.github.io/iverilog/) and [GTKWave](https://gtkwave.github.io/gtkwave/) (on Ubuntu: `sudo apt install iverilog gtkwave`).

```sh
make                          # test every part (13 checks: every input combination of every part)
make show A=5 B=3             # carry light show (DELAY=1 for slow motion)
make calc A=7 OP=sub B=5      # use the ALU: OP = add, sub, and, or
make wave                     # open the waveforms in GTKWave
```

Single parts: `make nand`, `make gates`, `make adders`, `make adder4`, `make alu`.

## How it's organised

```
src/
  nand.v           the one gate: the only file with a logic operator
  nand_counter.v   bookkeeping: counts NANDs (not hardware)
  gates.v          NOT, AND, OR, XOR
  adders.v         half adder, full adder, lean full adder
  adder4.v         4-bit ripple-carry adder
  alu.v            multiplexer + 4-bit ALU
test/
  *_tb.v           a testbench for every part: tries every input and checks
                   every answer (all 1,024 ALU cases), plus the show, calculator
                   and waveform recorders
wave.gtkw          GTKWave layout: which wires to show and how
tools/animate.sh   paces the light show
```

A **testbench** is the lab bench around the chip. It isn't hardware itself, so it is allowed to use ordinary operators to work out the right answers.

## Ideas for later versions

This is Version 1 (V1). Some ideas for V2 and beyond:

- **Memory and a clock:** a flip-flop (also built from NANDs) that remembers a bit, then registers, then a tiny 4-bit CPU that runs a hand-written program
- **A carry-lookahead adder,** raced against the ripple adder in GTKWave
- **Real hardware:** load the ALU onto a cheap FPGA board and drive it with switches and LEDs
- **Link to project 1:** compile a line of C and follow it down to the CPU instructions and this kind of circuit

## Credit

The "build a computer from NAND alone" idea is famously taught by *Nand to Tetris* (Nisan & Schocken, *The Elements of Computing Systems*), which inspired this project. The design, code and text here are original, written in standard Verilog rather than that course's HDL.
