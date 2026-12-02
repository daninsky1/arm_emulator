//
// Created by daniel on 11/30/26.
//

#define once


#include <array>
#include <cstdint>


// CPSR / SPSR Flags
namespace PSR {
    constexpr uint32_t N_SHIFT = 31;
    constexpr uint32_t Z_SHIFT = 30;
    constexpr uint32_t C_SHIFT = 29;
    constexpr uint32_t V_SHIFT = 28;
    constexpr uint32_t N = 0b1 << N_SHIFT;    // Negative, condition code, user-writable bit
    constexpr uint32_t Z = 0b1 << Z_SHIFT;    // Zero,     condition code, user-writable bit
    constexpr uint32_t C = 0b1 << C_SHIFT;    // Carry,    condition code, user-writable bit
    constexpr uint32_t V = 0b1 << V_SHIFT;    // OVerflow, condition code, user-writable bit
    constexpr uint32_t NZCV = N | Z | C | V;
    constexpr uint32_t NZC = N | Z | C;
    // 27 Q Prior to ARMv5 must be treated as reserved bit
    // 26-25 RESERVED
    // 24 J Prior to ARMv5TEJ must be treated as reserved bit
    // 19-16 GE[3:0] Prior to ARMv6 must be treated as reserved bit
    // 15-10 RESERVED
    // 9 E Prior to ARMv6 must be treated as reserved bit
    // 8 A Prior to ARMv6 must be treated as reserved bit
    constexpr uint32_t I = 1u << 7;     // Disables IRQ interrupt, Privileged bit
    constexpr uint32_t F = 1u << 6;     // Disables FIQ interrupt, Privileged bit
    constexpr uint32_t T = 1u << 5;     // Select the current instruction set, Execution state bit
    // 4-0 M[4:0]
    constexpr uint32_t MODE_MASK = 0b11111;

    constexpr uint32_t RESERVED_MASK = 0b11111111111111111111100000000;
}

/* Thrirty-one General-purpose registers */
struct GPR {
    std::array<uint32_t, 16> r{};
    std::array<uint32_t, 2>  svc{};
    std::array<uint32_t, 2>  abt{};
    std::array<uint32_t, 2>  und{};
    std::array<uint32_t, 2>  irq{};
    std::array<uint32_t, 7>  fiq{};

    static constexpr uint8_t R0  = 0;
    static constexpr uint8_t R1  = 1;
    static constexpr uint8_t R2  = 2;
    static constexpr uint8_t R3  = 3;
    static constexpr uint8_t R4  = 4;
    static constexpr uint8_t R5  = 5;
    static constexpr uint8_t R6  = 6;
    static constexpr uint8_t R7  = 7;
    static constexpr uint8_t R8  = 8;
    static constexpr uint8_t R9  = 9;
    static constexpr uint8_t R10 = 10;
    static constexpr uint8_t R11 = 11;
    static constexpr uint8_t R12 = 12;
    static constexpr uint8_t R13 = 13;
    static constexpr uint8_t R14 = 14;
    static constexpr uint8_t R15 = 15;

    static constexpr uint8_t SP = R13;
    static constexpr uint8_t LR = R14;
    static constexpr uint8_t PC = R15;
};

/* Six status register */
struct SR {
    uint32_t cpsr{};  // Current Program Status Register
    uint32_t spsr_svc{};  // Saved Program Status Register
    uint32_t spsr_abt{};
    uint32_t spsr_und{};
    uint32_t spsr_irq{};
    uint32_t spsr_fiq{};
};
