#pragma once
#ifndef VIRTUALMACHINE_HPP
#define VIRTUALMACHINE_HPP
#include <cstdint>
#include <vector>
#include <map>
#include <string>
#include <array>
#include "VirtualMachineInterface.hpp"

namespace simmips {

    class VirtualMachine : public VirtualMachineInterface {
    public:
        VirtualMachine();
        VirtualMachine(const VirtualMachine& other);
        VirtualMachine(VirtualMachine&& other) noexcept;
        VirtualMachine& operator=(const VirtualMachine& other);
        VirtualMachine& operator=(VirtualMachine&& other) noexcept;

    
        std::size_t getMemorySize() const noexcept;
        std::size_t getInstructionSize() const noexcept;
        uint8_t getMemoryByte(uint32_t address) const;
        uint32_t getRegister(RegisterKind reg) const noexcept;
        uint32_t VirtualMachine::getRegister(int reg) const noexcept;
        uint32_t getCurrentSourceLine() const noexcept;
        bool isError() const noexcept;
        std::string getError() const noexcept;
        void step();
        struct Instruction 
        {
            std::string opcode;
            std::vector<std::string> reg;
        };
        void addInstruction(std::string opcode, const std::vector<std::string>& args);
        void addInstructionLabel(const std::string& label, std::uint32_t instructionIndex);
        void addLines(int pc, int line);
        void addConstants(const std::string& label, std::uint32_t constant);
        void addMemoryLabel(const std::string& label, std::uint32_t memoryIndex);
        void storeMemory(uint32_t address, const std::string& dataType, int32_t value);
        void storeMemory(uint32_t address, const std::string& dataType, const std::string& value);
        bool isValidMemoryAddress(int32_t address, uint8_t dataSize) const;
        int findLineNumber(int pc) const;
    private:
        std::array<std::int32_t, 35> registers;
        std::vector<std::uint8_t> memory;
        bool errorstate = false;
        std::map<std::string, std::uint32_t> memoryLabels;
        std::map<std::string, std::size_t> instructionLabels;
        std::vector<Instruction> program;
        std::map<std::string, std::uint32_t> workout;
        std::map<int, int> lines;
    };

} // namespace simmips
#endif