#pragma once
#include <cstdint>

enum class ALUOp { AND, OR };

struct ALUResult {
    uint32_t value;
};

class ALU {
public:
    ALUResult execute(uint32_t inputA, uint32_t inputB,
                      ALUOp op, bool invertA) const;
};
