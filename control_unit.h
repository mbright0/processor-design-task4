#pragma once
#include "alu.h"

struct Instruction {
    ALUOp op;
    bool  invertA;
    int   rd;
    int   rs1;
    int   rs2;
};

struct ControlSignals {
    ALUOp op;
    bool  invertA;
    bool  regWrite;
};

class ControlUnit {
public:
    Instruction    decode(uint32_t instr) const;
    ControlSignals signals(const Instruction& instr) const;
};
