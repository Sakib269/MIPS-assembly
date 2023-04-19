#include "VirtualMachine.hpp"
#include <stdexcept>
namespace simmips {

	VirtualMachine::VirtualMachine() : registers{}, memory(1024, 0), memoryLabels{}, instructionLabels{}, program{} {}

	VirtualMachine::VirtualMachine(const VirtualMachine& other) :
		registers{ other.registers }, memory{ other.memory }, memoryLabels{ other.memoryLabels }, instructionLabels{ other.instructionLabels }, program{ other.program } {}

	VirtualMachine::VirtualMachine(VirtualMachine&& other) noexcept :
		registers{ std::move(other.registers) }, memory{ std::move(other.memory) },
		memoryLabels{ std::move(other.memoryLabels) }, instructionLabels{ std::move(other.instructionLabels) }, program{ std::move(other.program) } {}

	VirtualMachine& VirtualMachine::operator=(const VirtualMachine& other) {
		registers = other.registers;
		memory = other.memory;
		memoryLabels = other.memoryLabels;
		instructionLabels = other.instructionLabels;
		program = other.program;
		return *this;
	}

	VirtualMachine& VirtualMachine::operator=(VirtualMachine&& other) noexcept {
		registers = std::move(other.registers);
		memory = std::move(other.memory);
		memoryLabels = std::move(other.memoryLabels);
		instructionLabels = std::move(other.instructionLabels);
		program = std::move(other.program);
		return *this;
	}

	// Implement VirtualMachineInterface methods and any other public members needed
	// ...
	std::size_t VirtualMachine::getMemorySize() const noexcept {
		return memory.size();
	}

	std::size_t VirtualMachine::getInstructionSize() const noexcept {
		return program.size();
	}

	uint8_t VirtualMachine::getMemoryByte(uint32_t address) const {
		if (address < memory.size()) {
			return memory[address];
		}
		else {
			throw std::range_error("Invalid memory address");
		}
	}

	uint32_t VirtualMachine::getRegister(RegisterKind reg) const noexcept {
		return registers[reg];
	}

	uint32_t VirtualMachine::getCurrentSourceLine() const noexcept {
		// This is just an example. You may need to modify this based on how you store source line information.
		return registers[RegisterPC];
	}

	bool VirtualMachine::isError() const noexcept {
		// Implement your error checking logic here.
		// For example, you can use a boolean flag to indicate whether the VM is in an error state.
		return false;
	}

	std::string VirtualMachine::getError() const noexcept {
		// Implement your error message retrieval logic here.
		// If the VM is not in an error state, return an empty string.
		return "";
	}

	void VirtualMachine::step() {
		// Implement the logic for executing one instruction here.
		// Update memory, registers, program counter, and error state if necessary.
		// If the VM is in an error state, this method should have no effect.
	}
} // namespace simmips
