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

    private:
        // Data structure 1: Registers
        std::array<std::uint32_t, 34> registers;

        // Data structure 2: Memory
        std::vector<std::uint8_t> memory;

        // Data structure 3a: Label to memory location associations
        std::map<std::string, std::uint32_t> memoryLabels;

        // Data structure 3b: Label to instruction index associations
        std::map<std::string, std::size_t> instructionLabels;

        // Data structure 4: Program
        using Opcode = std::uint32_t;
        using Operand = std::uint32_t;
        std::vector<std::pair<Opcode, std::vector<Operand>>> program;
    };

} // namespace simmips
#endif