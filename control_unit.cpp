#include "control_unit.h"

Instruction ControlUnit::decode(uint32_t instr) const {
    Instruction i;
    i.op      = ((instr >> 26) & 0x1) ? ALUOp::OR : ALUOp::AND;
    i.invertA = (instr >> 25) & 0x1;
    i.rd      = (instr >> 16) & 0x7;
    i.rs1     = (instr >> 11) & 0x7;
    i.rs2     = (instr >>  6) & 0x7;
    return i;
}

ControlSignals ControlUnit::signals(const Instruction& instr) const {
    return { instr.op, instr.invertA, true };
}
