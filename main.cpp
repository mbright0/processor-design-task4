#include <iostream>
#include "datapath.h"

static uint32_t encode(int opcode, bool invertA, int rd, int rs1, int rs2) {
    return ((uint32_t)opcode  << 26)
         | ((uint32_t)invertA << 25)
         | ((uint32_t)rd      << 16)
         | ((uint32_t)rs1     << 11)
         | ((uint32_t)rs2     <<  6);
}

static uint32_t PROGRAM[] = {
    encode(0, false, 4, 0, 1),
    encode(0, true,  6, 2, 3),
    encode(1, false, 0, 4, 6),
};

static const char* MNEMONICS[] = {
    "and  t4, t0, t1",
    "and  t6, ~t2, t3",
    "or   t0, t4, t6",
};

int main() {
    uint32_t A = 1, B = 1, C = 0, D = 1;

    std::cout << "=== Single-Cycle Processor Simulation ===\n";
    std::cout << "Inputs: A=" << A << " B=" << B << " C=" << C << " D=" << D << "\n\n";

    Datapath dp;
    dp.loadInputs(A, B, C, D);

    for (int pc = 0; pc < 3; pc++) {
        std::cout << "-- Cycle " << pc + 1 << ": " << MNEMONICS[pc] << "\n";
        dp.execute(PROGRAM[pc]);
        std::cout << "  [Registers]\n";
        dp.dumpRegisters();
        std::cout << "\n";
    }

    uint32_t expected = (A & B) | ((~C & 1) & D);
    std::cout << "=== Validation ===\n";
    std::cout << "  t4 (A&B)  = " << (A & B) << "\n";
    std::cout << "  t6 (~C&D) = " << ((~C & 1) & D) << "\n";
    std::cout << "  t0 (Y)    = " << expected << "\n";

    return 0;
}
