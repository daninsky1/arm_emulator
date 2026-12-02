//
// Created by daniel on 11/30/26.
//

#pragma once

#include <stdint.h>


/*
 * Instruction Type
 * Branch instructions
 * Data-processing instructions | page A1-7
 * Status register transfer instructions | page A1-8
 * Load and store instructions | page A1-8
 * Coprocessor instructions | page A1-10
 * Exception-generating instructions | page A1-10.
*/
enum class InstructionType {
    DATA_PROCESSING,
    LOAD_STORE,
    BRANCH,
    STATUS_REGISTER_TRANSFER,
    COPROCESSOR,
    EXCEPTION_GENERATING,
    UNDEFINED
};

enum class Instruction {
    AND,        // Data processing instructions
    EOR,
    SUB,
    RSB,
    ADD,
    ADC,
    SBC,
    RSC,
    TST,
    TEQ,
    CMP,
    CMN,
    ORR,
    MOV,
    BIC,
    MVN,
    MLA,        // Multiply instructions
    MUL,
    SMLA,
    SMLAD,
    SMLAL,
    SMLAL_XY,
    SMLALD,
    SMLAW,
    SMLSD,
    SMLSLD,
    SMMLA,
    SMMLS,
    SMMUL,
    SMUAD,
    SMUL,
    SMULL,
    SMULW,
    SMUSD,
    UMAAL,
    UMLAL,
    UMULL,
    MRS,        // Status register access instructions
    MSR,
    CPS,
    SETEND,
    LDR,        // Load and store instructions
    LDRB,
    LDRBT,
    LDRH,
    LDRSB,
    LDRSH,
    LDRT,
    STR,
    STRB,
    STRBT,
    STRH,
    STRT,
    LDM,        // Load and store multiple
    STM,
    B_BL,       // Branch instructions
    BX,
    SWP,        // Semaphore instructions
    SWPB,
    BKPT,       // Exception-generating instructions
    SWI,
    CDP,        // Coprocessor instructions
    LDC,
    MCR,
    MCRR,
    MRC,
    MRRC,
    STC,
};

namespace Opcode {
    enum class Cond : uint8_t {
        EQ    = 0b0000, // Z == 1
        NE    = 0b0001, // Z == 0
        CS_HS = 0b0010, // C == 1
        CC_LO = 0b0011, // C == 0
        MI    = 0b0100, // N == 1
        PL    = 0b0101, // N == 0
        VS    = 0b0110, // V == 1
        VC    = 0b0111, // V == 0
        HI    = 0b1000, // C == 1 && Z == 0
        LS    = 0b1001, // C == 0 || Z == 1
        GE    = 0b1010, // N == V
        LT    = 0b1011, // N != V
        GT    = 0b1100, // Z == 0 && N == V
        LE    = 0b1101, // Z == 1 || N != V
        AL    = 0b1110, // Always execute
        UNCONDITIONAL = 0b1111  // Unpredictable prior to ARMv5
    };
}

/*
 * Data processing instruction codec
 *
 * Instruction encoding conventions:
 *
 * 1-bit boolean flag:
 *   - Use only FLAG.
 *   - No SHIFT or VALUE is normally needed.
 *   - Use the *_FLAG suffix instead of *_MASK to make it explicit that
 *     the constant represents a single boolean bit.
 *
 *   constexpr uint32_t P_FLAG = 1u << 24;
 *   bool p = (raw & P_FLAG) != 0;
 *
 * Multi-bit field that can hold multiple enumerated values:
 *   - Use MASK + SHIFT.
 *   - Extract and normalize the value before using it.
 *
 *   constexpr uint32_t RN_SHIFT = 16;
 *   constexpr uint32_t RN_MASK  = 0b1111 << RN_SHIFT;
 *   auto rn = (raw & RN_MASK) >> RN_SHIFT;
 *
 * Raw instruction pattern:
 *   - Use MASK + VALUE when the expected pattern contains specific 0 and 1 bits.
 *
 *   constexpr uint32_t MASK  = 0b1111 << 24;
 *   constexpr uint32_t VALUE = 0b1110u << 24;
 *
 *   if ((raw & MASK) == VALUE) { ... }
 *
 * Pattern where every relevant bit must be 1:
 *   - VALUE is redundant; compare directly against MASK.
 *
 *   if ((raw & MASK) == MASK) { ... }
 *
 * Important:
 *   if (raw & MASK)
 *
 * only checks whether AT LEAST ONE masked bit is set.
 * It does not check whether all masked bits match.
 *
 * Naming rules:
 *   *_FLAG       -> single-bit boolean flag
 *   *_MASK       -> selects multiple bits
 *   *_SHIFT      -> normalizes/extracts a multi-bit field
 *   *_VALUE      -> expected raw bit pattern
 *
 * Literal suffix:
 *   - Use unsigned literals for bit operations: 1u, 0b111, etc.
 *   - Normalized enum values do not need the 'u' suffix.
 */
namespace IEnc {
    // Common instruction fields
    constexpr uint32_t COND_SHIFT  = 28;
    constexpr uint32_t COND_MASK   = 0b1111 << COND_SHIFT;
    constexpr uint32_t CLASS_SHIFT = 25;
    constexpr uint32_t CLASS_MASK  = 0b111 << CLASS_SHIFT;

    namespace Cond {
        constexpr uint8_t UNCONDITIONAL_VALUE = 0b1111;
    }

    enum class Class : uint8_t {
        C000     = 0b000,
        C001     = 0b001,
        LS       = 0b010,    // Load/store single data transfer
        C011     = 0b011,
        LSM      = 0b100,    // Load/store multiple data transfer
        BRANCH   = 0b101,    // Branch and branch with link
        COPLSDRT = 0b110,    // Coprocessor load/store and double register transfers
        C111     = 0b111,
    };

    namespace C000 {
        // Decode patterns
        constexpr uint32_t MULT_MLS_DEC_MASK = (0b1 << 7) | (0b1 << 4);
        constexpr uint32_t MLS_VALUE = MULT_MLS_DEC_MASK;     // Miscellaneous loads/stores instructions pattern

        constexpr uint32_t MISC_DEC_MASK = (0b11 << 23) | (0b1 << 20);
        constexpr uint32_t MISC_VALUE    = 0b1 << 24;     // Miscellaneous instructions decode pattern
    }

    namespace C001 {
        constexpr uint32_t DECODE_MASK = (0b11 << 23) | (0b11 << 20);

        // Move immediate to status register flags
        constexpr uint32_t MISR_VALUE = (0b10 << 23) | (0b10 << 20);  // Move immediate to status register decode pattern
        constexpr uint32_t MASK_SHIFT = 16;
        constexpr uint32_t MASK_MASK  = 0b1111 << MASK_SHIFT;
        constexpr uint32_t SBO_SHIFT  = 12;
        constexpr uint32_t SBO_MASK   = 0b1111 << SBO_SHIFT;

        // Undefined instruction flags
        constexpr uint32_t UNDEFINED_VALUE = 0b10 << 23;       // Undefined instruction decode pattern

        // Data processing immediate flags
        constexpr uint32_t OPCODE_SHIFT = 21;
        constexpr uint32_t OPCODE_MASK = 0b1111 << OPCODE_SHIFT;
        constexpr uint32_t RN_FLAG = 0b1 << 20;
        constexpr uint32_t RN_MASK = MASK_MASK;
        constexpr uint32_t RD_MASK = SBO_MASK;

        // Common flags
        constexpr uint32_t ROTATE_SHIFT = 8;
        constexpr uint32_t ROTATE_MASK  = 0b1111 << ROTATE_SHIFT;
        constexpr uint32_t IMMEDIATE_MASK = 0xFF;
    }

    namespace C010_LSIO {


        constexpr uint32_t RN_SHIFT = 16;
        constexpr uint32_t RN_MASK  = 0b1111 << RN_SHIFT;
        constexpr uint32_t RD_SHIFT = 12;
        constexpr uint32_t RD_MASK  = 0b1111 << RD_SHIFT;

        constexpr uint32_t IMMEDIATE_MASK = 0xFFF;
    }

    namespace C011 {
        constexpr uint32_t ARCH_UNDEF_MASK  = (0b11111 << 20) | (0b1111 << 4);
        constexpr uint32_t ARCH_UNDEF_VALUE = (0b11111 << 20) | (0b1111 << 4);

        constexpr uint32_t P_MASK = 0b1 << 24;
        constexpr uint32_t U_MASK = 0b1 << 23;
        constexpr uint32_t B_MASK = 0b1 << 22;
        constexpr uint32_t W_MASK = 0b1 << 21;
        constexpr uint32_t L_MASK = 0b1 << 20;

        constexpr uint32_t RN_SHIFT = 16;
        constexpr uint32_t RN_MASK  = 0b1111 << RN_SHIFT;
        constexpr uint32_t RD_SHIFT = 12;
        constexpr uint32_t RD_MASK  = 0b1111 << RD_SHIFT;
        constexpr uint32_t SHIFT_AMOUNT_SHIFT = 7;
        constexpr uint32_t SHIFT_AMOUNT_MASK  = 0b11111u << SHIFT_AMOUNT_SHIFT;
        constexpr uint32_t SHIFT_SHIFT = 5;
        constexpr uint32_t SHIFT_MASK  = 0b11 << SHIFT_SHIFT;

        // Media instruction when set and load/store register offset when clear
        constexpr uint32_t MEDIA_MASK = 0b1 << 4;

        constexpr uint32_t RM_MASK = 0b1111;
    }

    namespace C100_LSMU {
        constexpr uint32_t P_FLAG = 0b1 << 24;
        constexpr uint32_t U_FLAG = 0b1 << 23;
        constexpr uint32_t S_FLAG = 0b1 << 22;
        constexpr uint32_t W_FLAG = 0b1 << 21;
        constexpr uint32_t L_FLAG = 0b1 << 20;

        constexpr uint32_t RN_SHIFT = 16;
        constexpr uint32_t RN_MASK  = 0b1111 << RN_SHIFT;

        constexpr uint32_t REG_LIST_MASK = 0xFF'FF;
    }

    namespace C110_COP {
        constexpr uint32_t P_FLAG = 0b1 << 24;
        constexpr uint32_t U_FLAG = 0b1 << 23;
        constexpr uint32_t N_FLAG = 0b1 << 22;
        constexpr uint32_t W_FLAG = 0b1 << 21;
        constexpr uint32_t L_FLAG = 0b1 << 20;

        constexpr uint32_t RN_SHIFT = 16;
        constexpr uint32_t RN_MASK  = 0b1111 << RN_SHIFT;
        constexpr uint32_t CRD_SHIFT = 12;
        constexpr uint32_t CRD_MASK  = 0b1111 << CRD_SHIFT;
        constexpr uint32_t CPN_SHIFT = 8;
        constexpr uint32_t CPN_MASK  = 0b1111 << CPN_SHIFT;

        constexpr uint32_t OFFSET_MASK  = 0xFF;
    }

    namespace C111 {
        namespace SWI {
            constexpr uint32_t SWI_FLAG     = 0b1 << 24;
            constexpr uint32_t NUMBER_MASK  = 0xFF'FF'FF;
            constexpr uint32_t PREFIX_SHIFT = 24;
            constexpr uint32_t PREFIX_MASK  = 0b1111 << PREFIX_SHIFT;
        }
        namespace COP {
            // Register transfer
            constexpr uint32_t RT_OPCODE1_SHIFT = 21;
            constexpr uint32_t RT_OPCODE1_MASK  = 0b111 << RT_OPCODE1_SHIFT;
            constexpr uint32_t L_FLAG           = 0b1 << 20;
            constexpr uint32_t RD_SHIFT         = 12;
            constexpr uint32_t RD_MASK          = 0b1111 << RD_SHIFT;

            // Data Transfer
            constexpr uint32_t DP_OPCODE1_SHIFT = 20;
            constexpr uint32_t DP_OPCODE1_MASK  = 0b1111 << DP_OPCODE1_SHIFT;
            constexpr uint32_t CRD_MASK         = RD_MASK;

            // Common flags
            constexpr uint32_t CRN_SHIFT     = 16;
            constexpr uint32_t CRN_MASK      = 0b1111 << CRN_SHIFT;
            constexpr uint32_t OPCODE2_SHIFT = 6;
            constexpr uint32_t OPCODE2_MASK  = 0b111 << OPCODE2_SHIFT;
            constexpr uint32_t RT_FLAG       = 0b1 << 4;      // Register transfer when set, data processing when clear
            constexpr uint32_t CRM_MASK      = 0b1111;
        }
    }
}

// Data processing
namespace DP {
    // Common flags
    constexpr uint32_t I_FLAG       = 0b1 << 25;       // 1 = immediate, 0 = by register
    constexpr uint32_t OPCODE_SHIFT = 21;
    constexpr uint32_t OPCODE_MASK  = 0b1111 << OPCODE_SHIFT;
    constexpr uint32_t S_FLAG       = 0b1 << 20;
    constexpr uint32_t RN_SHIFT     = 16;
    constexpr uint32_t RN_MASK      = 0b1111 << RN_SHIFT;
    constexpr uint32_t RD_SHIFT     = 12;
    constexpr uint32_t RD_MASK      = 0b1111 << RD_SHIFT;
    // TODO: Verify if is necessary shifter mask to get shifter fields
    constexpr uint32_t SHIFTER_MASK = 0xFFF;
    constexpr uint32_t SHFT_OP_BIT31_FLAG = 0b1 << 31;       // Shifter operand 31bit flag

    // Data processing register flags
    constexpr uint32_t RS_SHIFT = 8;
    constexpr uint32_t RS_MASK  = 0b1111 << RS_SHIFT;

    constexpr uint32_t SHIFT_AMOUNT_SHIFT = 7;
    constexpr uint32_t SHIFT_AMOUNT_MASK  = 0b11111 << SHIFT_AMOUNT_SHIFT;
    constexpr uint32_t SHIFT_SHIFT = 5;
    constexpr uint32_t SHIFT_MASK  = 0b11 << SHIFT_SHIFT;
    constexpr uint32_t BIT7_MASK = 0b1 << 7;
    constexpr uint32_t REG_MASK  = 0b1 << 4;

    constexpr uint32_t REG_OFF_IDX_MASK = SHIFT_AMOUNT_MASK | SHIFT_MASK | REG_MASK;

    constexpr uint32_t RM_MASK     = 0b1111;

    // Data processing immediate shift flags

    // Data processing immediate
    constexpr uint32_t ROTATE_SHIFT = 8;
    constexpr uint32_t ROTATE_MASK  = 0b1111 << ROTATE_SHIFT;
    constexpr uint32_t IMM_MASK  = 0xFF;

    enum class Opcode : uint8_t {
        AND = 0b0000,
        EOR = 0b0001,
        SUB = 0b0010,
        RSB = 0b0011,
        ADD = 0b0100,
        ADC = 0b0101,
        SBC = 0b0110,
        RSC = 0b0111,
        TST = 0b1000,
        TEQ = 0b1001,
        CMP = 0b1010,
        CMN = 0b1011,
        ORR = 0b1100,
        MOV = 0b1101,
        BIC = 0b1110,
        MVN = 0b1111
    };

    namespace Shift {
        constexpr uint8_t LSL = 0b00;   // Logical Shift Left
        constexpr uint8_t LSR = 0b01;   // Logical Shift Right
        constexpr uint8_t ASR = 0b10;   // Arithmetic Shift Right
        constexpr uint8_t RTR = 0b11;   // Rotate Right
    }
}

// Branch
namespace B {
    constexpr uint32_t L_FLAG = 0b1 << 24;
    constexpr uint32_t OFFSET_MASK     = 0xFFFFFF;
    constexpr uint32_t OFFSET_MSB_MASK = 0x800000;
}

namespace LS {
    constexpr uint32_t I_FLAG = 0b1 << 25;       // 0 = immediate, 1 = by register
    constexpr uint32_t P_FLAG = 0b1 << 24;
    constexpr uint32_t U_FLAG = 0b1 << 23;
    constexpr uint32_t B_FLAG = 0b1 << 22;
    constexpr uint32_t W_FLAG = 0b1 << 21;
    constexpr uint32_t L_FLAG = 0b1 << 20;

    constexpr uint32_t RN_SHIFT = 16;
    constexpr uint32_t RN_MASK  = 0b1111 << RN_SHIFT;
    constexpr uint32_t RD_SHIFT = 12;
    constexpr uint32_t RD_MASK  = 0b1111 << RD_SHIFT;

    constexpr uint32_t ADDR_MODE_MASK = 0xFFF;

    constexpr uint32_t SHIFT_IMM_SHIFT = 7;
    constexpr uint32_t SHIFT_IMM_MASK  = 0b11111 << SHIFT_IMM_SHIFT;
    constexpr uint32_t SHIFT_SHIFT = 5;
    constexpr uint32_t SHIFT_MASK  = 0b11 << SHIFT_SHIFT;
    constexpr uint32_t BIT4_MASK  = 0b1 << 4;

    constexpr uint32_t REG_OFF_IDX_MASK = SHIFT_IMM_MASK | SHIFT_MASK | BIT4_MASK;

    constexpr uint32_t RM_MASK     = 0b1111;
} // namespace LS

// Miscellaneous Loads and Stores
namespace MLS {
    constexpr uint32_t P_FLAG = 0b1 << 24;
    constexpr uint32_t U_FLAG = 0b1 << 23;
    constexpr uint32_t I_FLAG = 0b1 << 22;  // Immediate offset/index
    constexpr uint32_t W_FLAG = 0b1 << 21;
    constexpr uint32_t L_FLAG = 0b1 << 20;
    constexpr uint32_t S_FLAG = 0b1 << 6;
    constexpr uint32_t H_FLAG = 0b1 << 5;

    constexpr uint32_t RN_SHIFT = 16;
    constexpr uint32_t RN_MASK  = 0b1111 << RN_SHIFT;
    constexpr uint32_t RD_SHIFT = 12;
    constexpr uint32_t RD_MASK  = 0b1111 << RD_SHIFT;

    constexpr uint32_t ADDR_MODE1_MASK  = 0xF;
    constexpr uint32_t ADDR_MODE2_SHIFT = 8;
    constexpr uint32_t ADDR_MODE2_MASK  = 0xF << ADDR_MODE2_SHIFT;
}

namespace LSM {
    constexpr uint32_t P_MASK = 0b1 << 24;
    constexpr uint32_t U_MASK = 0b1 << 23;
    constexpr uint32_t S_MASK = 0b1 << 22;
    constexpr uint32_t W_MASK = 0b1 << 21;
    constexpr uint32_t L_MASK = 0b1 << 20;

    constexpr uint32_t REG_LIST_MASK = 0xFFFF;
}

enum class InstructionSet { ARM, THUMB };

namespace Bit {
    constexpr uint32_t WORD_MSB = 31;
    constexpr uint32_t WORD_MSB_MASK = 0b1 << WORD_MSB;     // Arm Word (32-bit) MSB bit
}
