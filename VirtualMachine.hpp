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
        // Constructors and assignment operators for value and move semantics
        VirtualMachine();
        VirtualMachine(const VirtualMachine& other);
        VirtualMachine(VirtualMachine&& other) noexcept;
        VirtualMachine& operator=(const VirtualMachine& other);
        VirtualMachine& operator=(VirtualMachine&& other) noexcept;

        // VirtualMachineInterface implementation
        // ...
        std::size_t getMemorySize() const noexcept;
        std::size_t getInstructionSize() const noexcept;
        uint8_t getMemoryByte(uint32_t address) const;
        uint32_t getRegister(RegisterKind reg) const noexcept;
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
        void addConstants(const std::string& label, std::uint32_t constant);
        void addMemoryLabel(const std::string& label, std::uint32_t memoryIndex);
        void storeMemory(uint32_t address, const std::string& dataType, int32_t value);
        void storeMemory(uint32_t address, const std::string& dataType, const std::string& value);
        
        //void VirtualMachine::executeInstruction(const std::string& opcode, const std::vector<std::string>& args);
        bool isValidMemoryAddress(int32_t address, uint8_t dataSize) const;
    private:
        // Data structure 1: Registers
        std::array<std::uint32_t, 34> registers;
        //std::array<std::string, 1000> instructionarr;
        // Data structure 2: Memory
        std::vector<std::uint8_t> memory;
        bool errorstate = false;

        // Data structure 3a: Label to memory location associations
        std::map<std::string, std::uint32_t> memoryLabels;

        // Data structure 3b: Label to instruction index associations
        std::map<std::string, std::size_t> instructionLabels;

        // Data structure 4: Program
        std::vector<Instruction> program;
        std::map<std::string, std::uint32_t> workout;
    };

} // namespace simmips
#endif