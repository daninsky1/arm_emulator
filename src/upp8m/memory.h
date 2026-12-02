//
// Created by daniel on 10/2/26.
//

#pragma once

#include <cstdint>
#include <filesystem>
#include <vector>
#include <elf.h>
#include <optional>


/* Adress Space
 * For now is a flat RAM only address space
 */
class Bus {
public:
    static constexpr size_t MEMORY_SIZE = 4 * 1024;

    uint32_t readWord(uint32_t address) const;
    void writeWord(uint32_t address, uint32_t);
    uint16_t readHalfword(uint32_t address) const;
    void writeHalfword(uint32_t address, uint16_t);
    uint8_t readByte(uint32_t address) const;
    void writeByte(uint32_t address, uint8_t);
private:
    std::vector<uint8_t> memory = std::vector<uint8_t>();
};

std::vector<uint8_t> loadElf(const std::filesystem::path& path);

std::optional<const Elf32_Ehdr> readElfHeader(const std::vector<uint8_t>& file);

std::optional<std::vector<Elf32_Phdr>> readElfProgramHeaders(const std::vector<uint8_t>& file, const Elf32_Ehdr& header);

std::vector<uint8_t> readProgramSegment(const std::vector<uint8_t>& elf, std::vector<Elf32_Phdr>& programHeader);

uint8_t readByte(Bus& memory, uint32_t address);

uint16_t readHalfword(Bus& memory, uint32_t address);

uint32_t readWord(Bus& memory, uint32_t address);

void writeByte(Bus& memory, uint32_t address, uint8_t value);

void writeHalfword(Bus& memory, uint32_t address, uint16_t value);

void writeWord(Bus& memory, uint32_t address, uint32_t value);
