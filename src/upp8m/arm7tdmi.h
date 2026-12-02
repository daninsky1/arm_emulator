//
// Created by daniel on 10/1/26.
//

#pragma once


#include <array>
#include <string>
#include <vector>

#include "instruction_consts.h"
#include "instruction_data.h"
#include "memory.h"
#include "register.h"

void CRASH_THIS_FUCKER(std::string message);

const std::string UNPREDICTABLE_MSG = "UNPREDICTABLE. OH MY GOOOOOOOOOOOD!\n";

namespace AddressSpace {
    constexpr uint32_t MIN = 0x00000000;
    constexpr uint32_t MAX = 0xFFFFFFFF;
    constexpr uint32_t W_ALIGN_MASK = 0b11;
    constexpr uint32_t HW_ALIGN_MASK = 0b1;
}

enum class ProcessorMode : uint8_t {
    USER       = 0b10000,
    FIQ        = 0b10001,
    IRQ        = 0b10010,
    SUPERVISOR = 0b10011,
    ABORT      = 0b10111,
    UNDEFINED  = 0b11011,
    SYSTEM     = 0b11111,
};

enum class Endianness { LITTLE, BIG };

// ARMv4T ISA Implementation
class Arm7tdmi {
public:
    uint32_t instructionStep() const;
    uint32_t r(uint8_t index) const;
    void r(uint8_t index, uint32_t value);
    uint32_t fetchPC() const;
    uint32_t cpsr() const;
    void cpsr(uint32_t value);
    uint32_t spsr() const;
    void spsr(uint32_t value);
    void copySpsr2Cpsr();
    void clearPcWritten();
    bool pcWritten() const;

    void mode(ProcessorMode mode);
    ProcessorMode mode(ProcessorMode mode) const;

    GPR& getRegisters();
    SR& getStatusRegisters();

    uint32_t readWord(uint32_t address) const;
    void writeWord(uint32_t address, uint32_t value);
    uint16_t readHalfword(uint32_t address) const;
    void writeHalfword(uint32_t address, uint16_t value);
    uint8_t readByte(uint32_t address) const;
    void writeByte(uint32_t address, uint8_t value);

private:
    GPR registers{};
    SR statusRegisters{};
    Endianness endianness = Endianness::LITTLE;
    ProcessorMode processorMode = ProcessorMode::USER;
    InstructionSet instructionSet = InstructionSet::ARM;
    bool _pcWritten = false;
    Bus bus{};      // Could be pluggable
};

void reset(Arm7tdmi& cpu);

void undefinedInstruction(Arm7tdmi& cpu);

void softwareInterrupt(Arm7tdmi& cpu);

void prefetchAbort(Arm7tdmi& cpu);

void dataAbort(Arm7tdmi cpu);

void irq(Arm7tdmi& cpu);

void fiq(Arm7tdmi& cpu);

DecodedInstruction decodeInstruction(uint32_t rawInstruction);

void executeProgram(Arm7tdmi& cpu, const std::vector<uint8_t> &program);

std::string showRegisterState(Arm7tdmi& cpu);
