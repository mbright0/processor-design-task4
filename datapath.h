#pragma once
#include "register_file.h"
#include "alu.h"
#include "control_unit.h"

class Datapath {
public:
    Datapath();
    void     loadInputs(uint32_t A, uint32_t B, uint32_t C, uint32_t D);
    uint32_t execute(uint32_t instrWord);
    void     dumpRegisters() const;
private:
    RegisterFile rf;
    ALU          alu;
    ControlUnit  cu;
};
