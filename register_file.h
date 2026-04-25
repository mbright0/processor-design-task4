#pragma once
#include <cstdint>
#include <string>

class RegisterFile {
public:
    RegisterFile();
    uint32_t read(int reg) const;
    void     write(int reg, uint32_t value, bool writeEnable);
    void     dump() const;
    static std::string name(int reg);
private:
    uint32_t regs[8];
};
