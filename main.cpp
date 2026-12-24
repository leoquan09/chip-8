#include <array>
#include <cstdint>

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
