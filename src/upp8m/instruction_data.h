//
// Created by daniel on 11/30/26.
//

#pragma once
#include <variant>

// Data processing
namespace DP {
    struct Data {
        Opcode opcode;
        bool i;         // Is immediate
        bool s;         // Updates CPSR when set
        uint8_t rn;
        uint8_t rd;
        uint16_t shifterOperand;

        uint8_t rotateImm() const;
        uint8_t immed8() const;

        uint8_t rm() const;

        bool isShftByReg() const;

        uint8_t rs() const;
        uint8_t shiftImm() const;
        uint8_t shift() const;
        bool isByRegOffIdx() const;
    };

    struct ShftOperand {
        uint32_t operand{};
        bool shftCarryOut{};
    };
}

// Branch
namespace B {
    struct Data {
        bool l;         // L bit 24
        uint32_t signedImmed24;
    };
}

namespace LS {
    /*
     * p = 0 post-indexed addressing.
     *   = 1 the use of offset addressing o rpre-indexed addressing (the w bit determines which)
     * u = 0 offset is added to base register
     *   = 1 offset is subtracted from base register
     * b = 0 word access
     *   = 1 unsigned byte access
     * w = 0 p = 0 LDR, LDRB, STR, STRB and normal memory access
     *       p = 1 LDRBT, LDRT, STRBT, STRT and User mode memory access
     *   = 1 p = 0 base register is not updated (offset addressing)
     *       p = 1 base register is updated (pre-indexed addressing)
     * l = 0 store
     *   = 1 load
     */
    struct Data {
        bool i{};         // Is by register
        bool p{};
        bool u{};
        bool b{};
        bool w{};
        bool l{};
        uint8_t rn{};
        uint8_t rd{};
        uint16_t addrMode{};

        uint8_t rm() const;

        bool isByRegOffIdx() const;

        uint8_t shiftImm() const;
        uint8_t shift() const;
        bool isScaledReg() const;
    };

    struct AddrMode {
        uint32_t address{};
        // bool shftCarryOut{};
    };
} // namespace LS

// Miscellaneous Loads and Stores
namespace MLS {
    /*
     * p = 0
     *   = 1
     * u = 0
     *   = 1
     * i = 0 Register offset/index
     *   = 1 Immediate offset/index
     * w = 0
     *   = 1
     * l = 0
     *   = 1
     * s = 0
     *   = 1
     * h = 0
     *   = 1
     */
    struct Data {
        bool p{};
        bool u{};
        bool i{};   // Immediate offset/index
        bool w{};
        bool l{};
        bool s{};
        bool h{};
        uint8_t rn{};
        uint8_t rd{};
        uint8_t addrMode1{};
        uint8_t addrMode2{};
    };
}

namespace LSM {
    /*
     * p = 0 post-indexed addressing.
     *   = 1 the use of offset addressing o rpre-indexed addressing (the w bit determines which)
     * u = 0 transfer is made downwards base register
     *   = 1 transfer is made upwards base register
     * s = 1 LDMs loading from PC Loads CPSR from SPSR.
     *       LDMs not loading PC & STM: Uses User mode registers instead of current mode if in privileged mode.
     *       WARNING: LDM with S bit set is UNPREDICTABLE in User or System mode.
     * w = 1 update after transfer
     *       u = 0 increment base register
     *       u = 1 decrement base register
     * l = 0 store
     *   = 1 load
     */
    struct Data {
        bool i{};
        bool p{};
        bool u{};
        bool s{};
        bool w{};
        bool l{};

        uint8_t addrMode1{};
        uint8_t addrMode2{};
    };
}

struct Miscellaneous {
    // TODO: Check if miscellaneous instruction has usable fields on ARMv4T
};

using InstructionData = std::variant<
    DP::Data,
    B::Data,
    LS::Data,
    MLS::Data,
    LSM::Data,
    Miscellaneous
>;

struct DecodedInstruction {
    uint32_t rawInstruction;
    Instruction instruction;
    Opcode::Cond cond;   // 31-28 - condition
    IEnc::Class clazz;  // 27-24 - class
    InstructionData data;
    InstructionType type;   // Maybe is not needed
};
