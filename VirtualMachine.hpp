//#ifndef VIRTUALMACHINE_HPP
//#define VIRTUALMACHINE_HPP
//
//#include <cstdlib>
//#include <string>
//#include <cstdint>
//
//#include "VirtualMachineInterface.hpp"
//
//namespace simmips {
//
//    class VirtualMachine : public VirtualMachineInterface {
//    public:
//        VirtualMachine(std::size_t memory_size, std::size_t instruction_size);
//        std::size_t getMemorySize() const noexcept override;
//        std::size_t getInstructionSize() const noexcept override;
//        uint8_t getMemoryByte(uint32_t address) const override;
//        uint32_t getRegister(RegisterKind reg) const noexcept override;
//        uint32_t getCurrentSourceLine() const noexcept override;
//        bool isError() const noexcept override;
//        std::string getError() const noexcept override;
//        void step() override;
//
//        // Additional public members to set simulated memory, register contents, etc.
//        void setMemoryByte(uint32_t address, uint8_t value);
//        void setRegister(RegisterKind reg, uint32_t value);
//        void setCurrentSourceLine(uint32_t line_number);
//        void setError(const std::string& error);
//    private:
//        std::size_t memory_size_;
//        std::size_t instruction_size_;
//        uint8_t* memory_;
//        uint32_t registers_[35];
//        uint32_t current_source_line_;
//        bool is_error_;
//        std::string error_;
//    };
//
//} // end namespace simmips
//
//#endif
