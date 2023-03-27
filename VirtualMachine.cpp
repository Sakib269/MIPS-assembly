//#include "VirtualMachine.hpp"
//
//#include <stdexcept>
//
//namespace simmips {
//
//    VirtualMachine::VirtualMachine(std::size_t memory_size, std::size_t instruction_size)
//        : memory_size_{ memory_size },
//        instruction_size_{ instruction_size },
//        memory_{ new uint8_t[memory_size] },
//        registers_{ 0 },
//        current_source_line_{ 0 },
//        is_error_{ false },
//        error_{ "" }
//    {}
//
//    std::size_t VirtualMachine::getMemorySize() const noexcept {
//        return memory_size_;
//    }
//
//    std::size_t VirtualMachine::getInstructionSize() const noexcept {
//        return instruction_size_;
//    }
//
//    uint8_t VirtualMachine::getMemoryByte(uint32_t address) const {
//        if (address >= memory_size_) {
//            throw std::range_error("Invalid memory address");
//        }
//        return memory_[address];
//    }
//
//    uint32_t VirtualMachine::getRegister(RegisterKind reg) const noexcept {
//        return registers_[reg];
//    }
//
//    uint32_t VirtualMachine::getCurrentSourceLine() const noexcept {
//        return current_source_line_;
//    }
//
//    bool VirtualMachine::isError() const noexcept {
//        return is_error_;
//    }
//
//    std::string VirtualMachine::getError() const noexcept {
//        return error_;
//    }
//
//    void VirtualMachine::step() {
//        // Implement the step function
//    }
//
//    void VirtualMachine::setMemoryByte(uint32_t address, uint8_t value) {
//        if (address >= memory_size_) {
//            throw std::range_error("Invalid memory address");
//        }
//        memory_[address] = value;
//    }
//
//    void VirtualMachine::setRegister(RegisterKind reg, uint32_t value) {
//        registers_[reg] = value;
//    }
//
//    void VirtualMachine::setCurrentSourceLine(uint32_t line_number) {
//        current_source_line_ = line_number;
//    }
//
//    void VirtualMachine::setError(const std::string& error) {
//        is_error_ = true;
//        error_ = error;
//    }
//
//} // end namespace simmips
