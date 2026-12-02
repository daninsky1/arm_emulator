//
// Created by daniel on 11/30/26.
//

#pragma once
#include <cstdint>
#include <string>


/*
 * Highest 1    Reset
 *         2    Data Abort (including data TLB miss)
 *         3    FIQ
 *         4    IRQ
 *         5    Imprecise Abort (external abort) - ARMv6
 *         6    Prefetch Abort (including prefetch TLB miss)
 * Lowest  7    Undefined instruction and SWI
 */
enum class Exception {
    RESET,
    UNDEFINED_INSTRUCTION,
    SOFTWARE_INTERRUPT,
    PREFETCH_ABORT,
    DATA_ABORT,
    IRQ,
    FIQ
};

namespace ExceptionVecAddr {
    // Only normal address vector is supported by ARM7TDMI, DDI0210C 2.8.9
    constexpr uint32_t RESET                 = 0x00000000;
    constexpr uint32_t UNDEFINED_INSTRUCTION = 0x00000004;
    constexpr uint32_t SOFTWARE_INTERRUPT    = 0x00000008;
    constexpr uint32_t PREFETCH_ABORT        = 0x0000000C;
    constexpr uint32_t DATA_ABORT            = 0x00000010;
    constexpr uint32_t IRQ                   = 0x00000018;
    constexpr uint32_t FIQ                   = 0x00000001;
}

std::string exceptionDescription(Exception exception);
