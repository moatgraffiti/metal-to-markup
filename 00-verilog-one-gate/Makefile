# make <part>   build and test one part:  nand, gates, adders, adder4, alu
# make show A=5 B=3          watch the carry ripple through the 4-bit adder
# make calc A=7 OP=sub B=5   use the ALU (OP = add, sub, and, or)
# make wave                  open the adder's waveforms in GTKWave
# make all      test everything built so far
BUILD = build
IV    = iverilog -g2012 -s nand_counter   # -s: name the top modules, so unused parts aren't built too
CORE  = src/nand_counter.v src/nand.v

all: nand gates adders adder4 alu

nand: | $(BUILD)
	@$(IV) -s nand_tb -o $(BUILD)/nand test/nand_tb.v $(CORE)
	@vvp -n $(BUILD)/nand | grep -v '\$$finish'

# gate_tb.v is built once per gate, with the gate and its correct answer passed in
define gate
	@$(IV) -s gate_tb -o $(BUILD)/$(1) -DGATE=$(1) -DNAME='"$(2)"' -DEXPECT='$(3)' $(4) \
	    test/gate_tb.v src/gates.v $(CORE)
	@vvp -n $(BUILD)/$(1) | grep -v '\$$finish'
endef

gates: | $(BUILD)
	$(call gate,not_gate,NOT  (1 when a is 0),!a,-DONE_INPUT)
	$(call gate,and_gate,AND  (1 when both are 1),a & b,)
	$(call gate,or_gate,OR   (1 when either is 1),a | b,)
	$(call gate,xor_gate,XOR  (1 when they differ),a ^ b,)

# adder_tb.v is built once per adder
define adder
	@$(IV) -s adder_tb -o $(BUILD)/$(1) -DADDER=$(1) -DNAME='"$(2)"' $(3) \
	    test/adder_tb.v src/adders.v src/gates.v $(CORE)
	@vvp -n $(BUILD)/$(1) | grep -v '\$$finish'
endef

adders: | $(BUILD)
	$(call adder,half_adder,HALF ADDER  (two bits),)
	$(call adder,full_adder,FULL ADDER  (two bits + carry in; built from gates),-DFULL)
	$(call adder,full_adder_lean,FULL ADDER LEAN  (same job, hand-placed NANDs),-DFULL)

ADDER4 = src/adder4.v src/adders.v src/gates.v $(CORE)

adder4: | $(BUILD)
	@$(IV) -s adder4_tb -o $(BUILD)/adder4 test/adder4_tb.v $(ADDER4)
	@vvp -n $(BUILD)/adder4 | grep -v '\$$finish'

A ?= 5
B ?= 3
show: | $(BUILD)
	@$(IV) -s show_tb -o $(BUILD)/show test/show_tb.v $(ADDER4)
	@vvp -n $(BUILD)/show +A=$(A) +B=$(B) | grep -v '\$$finish' | tools/animate.sh

ALU = src/alu.v $(ADDER4)

alu: | $(BUILD)
	@$(IV) -s alu_tb -o $(BUILD)/alu test/alu_tb.v $(ALU)
	@vvp -n $(BUILD)/alu | grep -v '\$$finish'

OP ?= sub
calc: | $(BUILD)
	@$(IV) -s calc_tb -o $(BUILD)/calc test/calc_tb.v $(ALU)
	@vvp -n $(BUILD)/calc +A=$(A) +B=$(B) +OP=$(OP) | grep -v '\$$finish'

wave: | $(BUILD)
	@$(IV) -s wave_tb -o $(BUILD)/wave test/wave_tb.v $(ADDER4)
	@vvp -n $(BUILD)/wave | grep -v '\$$finish'
	@setsid -f gtkwave --rcvar 'do_initial_zoom_fit yes' build/wave.vcd wave.gtkw >/dev/null 2>&1
	@echo "GTKWave opened (build/wave.vcd)"

$(BUILD):
	@mkdir -p $(BUILD)

clean:
	rm -rf $(BUILD)

.PHONY: all nand gates adders adder4 show alu calc wave clean
