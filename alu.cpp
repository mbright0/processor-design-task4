#include "alu.h"

ALUResult ALU::execute(uint32_t inputA, uint32_t inputB,
                       ALUOp op, bool invertA) const {
    uint32_t a = invertA ? ~inputA : inputA;
    switch (op) {
        case ALUOp::AND: return { a & inputB };
        case ALUOp::OR:  return { a | inputB };
    }
    return { 0 };
}
