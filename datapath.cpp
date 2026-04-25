#include "datapath.h"
#include <iostream>

Datapath::Datapath() {}

void Datapath::loadInputs(uint32_t A, uint32_t B, uint32_t C, uint32_t D) {
    rf.write(0, A, true);
    rf.write(1, B, true);
    rf.write(2, C, true);
    rf.write(3, D, true);
}

uint32_t Datapath::execute(uint32_t instrWord) {
    Instruction    instr = cu.decode(instrWord);
    ControlSignals ctrl  = cu.signals(instr);

    uint32_t srcA = rf.read(instr.rs1);
    uint32_t srcB = rf.read(instr.rs2);

    std::cout << "  [Control] op=" << (ctrl.op == ALUOp::AND ? "AND" : "OR")
              << "  invertA=" << ctrl.invertA
              << "  regWrite=" << ctrl.regWrite << "\n";

    ALUResult res = alu.execute(srcA, srcB, ctrl.op, ctrl.invertA);
    rf.write(instr.rd, res.value, ctrl.regWrite);
    return res.value;
}

void Datapath::dumpRegisters() const {
    rf.dump();
}
