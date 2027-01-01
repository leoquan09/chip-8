#include <array>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <algorithm>

struct Chip8 {
    std::array<uint8_t, 4096> memory{};
    std::array<uint8_t, 16> V{};
    uint16_t I{0};
    uint16_t pc{0x200};
    std::array<uint16_t, 16> stack{};
    uint8_t sp{0};
    std::array<uint8_t, 64*32> gfx{};
};

uint16_t fetchOpCode(std::array<uint8_t, 4096>& memory, uint16_t& pc) {
    uint8_t hi {memory[pc]};
    uint8_t lo {memory[pc + 1]};
    pc = static_cast<uint16_t>(pc + 2);
    return static_cast<uint16_t>((static_cast<uint16_t>(hi) << 8 | lo));
}

bool loadROM(Chip8& cpu, const std::filesystem::path& filePath) {
    std::ifstream inFile(filePath, std::ios::binary);
    if (!inFile) return false;
    std::uintmax_t size {std::filesystem::file_size(filePath)};
    if (size > (4096 - 0x200) || size <= 0) {
        return false;
    }
    inFile.read(reinterpret_cast<char*>(cpu.memory.data() + 0x200), static_cast<std::streamsize>(size));
    if (!inFile) return false;
    
    cpu.pc = 0x200;
    return true;
}

void doZeroCommands(Chip8& cpu, const uint16_t& code) {
    switch (code)
    {
    case 0x00E0:
        cpu.gfx.fill(0);
        break;
    case 0x00EE: {
        if (cpu.sp == 0) {
            return;
        }
        cpu.sp = cpu.sp - 1;
        uint16_t top { cpu.stack[cpu.sp] };
        cpu.pc = top; 
    }
        break;
    default:
        break;
    }
    cpu.pc += 2;
}

void do1NNN(Chip8& cpu, const uint16_t& NNN) {
    cpu.pc = NNN;
}

void do2NNN(Chip8& cpu, const uint16_t& NNN) {
    if (cpu.sp >= 16) return;
    cpu.stack[cpu.sp] = cpu.pc;
    cpu.sp++;
    cpu.pc = NNN;
}

void do3NNN(Chip8& cpu, const uint16_t& NNN) {
    uint8_t x = (NNN & 0xF00u) >> 8;
    uint8_t NN = (NNN& 0x0FFu);
    if (cpu.V[x] == NN) {
        cpu.pc += 4;
    }
}

void do4XNN(Chip8& cpu, const uint16_t& NNN) {
    uint8_t x = (NNN & 0xF00u) >> 8;
    uint8_t NN = (NNN& 0x0FFu);
    if (cpu.V[x] != NN) {
        cpu.pc += 4;
    }
}

void do5XY0(Chip8& cpu, const uint16_t& XY0) {
    uint8_t x = (XY0 & 0xF00) >> 8;
    uint8_t y = (XY0 & 0x0F0) >> 4;
    if (cpu.V[x] == cpu.V[y]) {
        cpu.pc += 4;
    }
}

void do6xkk(Chip8& cpu, const uint16_t& XKK) {
    uint8_t x = (XKK & 0xf00) >> 8;
    uint16_t kk = (XKK & 0x0ff);
    cpu.V[x] = kk;
}
