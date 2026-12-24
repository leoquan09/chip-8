#include <array>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>

struct Chip8 {
    std::array<uint8_t, 4096> memory{};
    std::array<uint8_t, 16> V{};
    uint16_t I{0};
    uint16_t pc{0x200};
    std::array<uint16_t, 16> stack{};
    uint8_t sp{0};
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
    if (std::filesystem::file_size(filePath) > (4096 - 0x200) || std::filesystem::file_size(filePath) <= 0) {
        return false;
    }
    inFile.read(reinterpret_cast<char*>(cpu.memory.data() + 0x200), static_cast<std::streamsize>(std::filesystem::file_size(filePath)));
    if (!inFile) return false;
    
    cpu.pc = 0x200;
    return true;
}
