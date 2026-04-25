#include "register_file.h"
#include <iostream>
#include <stdexcept>

RegisterFile::RegisterFile() {
    for (auto& r : regs) r = 0;
}

uint32_t RegisterFile::read(int reg) const {
    if (reg < 0 || reg > 7) throw std::out_of_range("Register index out of range");
    return regs[reg];
}

void RegisterFile::write(int reg, uint32_t value, bool writeEnable) {
    if (!writeEnable) return;
    if (reg < 0 || reg > 7) throw std::out_of_range("Register index out of range");
    regs[reg] = value;
}

void RegisterFile::dump() const {
    for (int i = 0; i < 8; i++)
        std::cout << "  " << name(i) << " = " << regs[i] << "\n";
}

std::string RegisterFile::name(int reg) {
    return "t" + std::to_string(reg);
}
