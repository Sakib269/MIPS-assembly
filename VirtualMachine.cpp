#include "VirtualMachine.hpp"
#include "Parser.hpp"
#include "Token.hpp"
#include <stdexcept>
namespace simmips {

	VirtualMachine::VirtualMachine() : registers{}, memory(1024, 0), memoryLabels{}, instructionLabels{}, program{}, workout{},lines{}
	{
		std::fill(std::begin(registers), std::end(registers), 0);
		errorstate = false;
	}

	VirtualMachine::VirtualMachine(const VirtualMachine& other) :
		registers{ other.registers }, memory{ other.memory }, memoryLabels{ other.memoryLabels }, instructionLabels{ other.instructionLabels }, program{ other.program }, workout{ other.workout }, lines{other.lines}
	{
		std::fill(std::begin(registers), std::end(registers), 0);
		errorstate = false;
	}

	VirtualMachine::VirtualMachine(VirtualMachine&& other) noexcept :
		registers{ std::move(other.registers) }, memory{ std::move(other.memory) },
		memoryLabels{ std::move(other.memoryLabels) }, instructionLabels{ std::move(other.instructionLabels) }, program{ std::move(other.program) }, workout{ std::move(other.workout) }, lines{ std::move(other.lines) }
	{
		errorstate = false;
	}

	VirtualMachine& VirtualMachine::operator=(const VirtualMachine& other) {
		registers = other.registers;
		memory = other.memory;
		memoryLabels = other.memoryLabels;
		instructionLabels = other.instructionLabels;
		program = other.program;
		errorstate = other.errorstate;
		workout = other.workout;
		lines = other.lines;
		return *this;
	}

	VirtualMachine& VirtualMachine::operator=(VirtualMachine&& other) noexcept {
		registers = std::move(other.registers);
		memory = std::move(other.memory);
		memoryLabels = std::move(other.memoryLabels);
		instructionLabels = std::move(other.instructionLabels);
		program = std::move(other.program);
		errorstate = std::move(other.errorstate);
		workout = std::move(other.workout);
		lines = std::move(other.lines);
		return *this;
	}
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
	std::map<std::string, RegisterKind> registerMap =
	{
	{"$0", RegisterKind::Register00},
	{"$1", RegisterKind::Register01},
	{"$2", RegisterKind::Register02},
	{"$3", RegisterKind::Register03},
	{"$4", RegisterKind::Register04},
	{"$5", RegisterKind::Register05},
	{"$6", RegisterKind::Register06},
	{"$7", RegisterKind::Register07},
	{"$8", RegisterKind::Register08},
	{"$9", RegisterKind::Register09},
	{"$10", RegisterKind::Register10},
	{"$11", RegisterKind::Register11},
	{"$12", RegisterKind::Register12},
	{"$13", RegisterKind::Register13},
	{"$14", RegisterKind::Register14},
	{"$15", RegisterKind::Register15},
	{"$16", RegisterKind::Register16},
	{"$17", RegisterKind::Register17},
	{"$18", RegisterKind::Register18},
	{"$19", RegisterKind::Register19},
	{"$20", RegisterKind::Register20},
	{"$21", RegisterKind::Register21},
	{"$22", RegisterKind::Register22},
	{"$23", RegisterKind::Register23},
	{"$24", RegisterKind::Register24},
	{"$25", RegisterKind::Register25},
	{"$26", RegisterKind::Register26},
	{"$27", RegisterKind::Register27},
	{"$28", RegisterKind::Register28},
	{"$29", RegisterKind::Register29},
	{"$30", RegisterKind::Register30},
	{"$31", RegisterKind::Register31},
	{"$zero", RegisterKind::Register00},
	{"$at", RegisterKind::Register01},
	{"$v0", RegisterKind::Register02},
	{"$v1", RegisterKind::Register03},
	{"$a0", RegisterKind::Register04},
	{"$a1", RegisterKind::Register05},
	{"$a2", RegisterKind::Register06},
	{"$a3", RegisterKind::Register07},
	{"$t0", RegisterKind::Register08},
	{"$t1", RegisterKind::Register09},
	{"$t2", RegisterKind::Register10},
	{"$t3", RegisterKind::Register11},
	{"$t4", RegisterKind::Register12},
	{"$t5", RegisterKind::Register13},
	{"$t6", RegisterKind::Register14},
	{"$t7", RegisterKind::Register15},
	{"$s0", RegisterKind::Register16},
	{"$s1", RegisterKind::Register17},
	{"$s2", RegisterKind::Register18},
	{"$s3", RegisterKind::Register19},
	{"$s4", RegisterKind::Register20},
	{"$s5", RegisterKind::Register21},
	{"$s6", RegisterKind::Register22},
	{"$s7", RegisterKind::Register23},
	{"$t8", RegisterKind::Register24},
	{"$t9", RegisterKind::Register25},
	{"$k0", RegisterKind::Register26},
	{"$k1", RegisterKind::Register27},
	{"$gp", RegisterKind::Register28},
	{"$sp", RegisterKind::Register29},
	{"$fp", RegisterKind::Register30},
	{"$ra",RegisterKind::Register31},
	{"$pc",RegisterKind::RegisterPC},
	{"$hi",RegisterKind::RegisterHi},
	{"$lo",RegisterKind::RegisterLo}
	};
	RegisterKind stringToRegisterKind(const std::string& str) {
		auto it = registerMap.find(str);
		if (it != registerMap.end()) {
			return it->second;
		}
		throw std::runtime_error("Invalid register string");
	}
	int VirtualMachine::findLineNumber(int pc) const
	{
		auto it = lines.find(pc);
		if (it != lines.end())
		{
			// The PC value was found in the map, return the corresponding line number
			return it->second;
		}
		else
		{
			// The PC value was not found in the map, return a default value or handle the error as needed
			return -1;
		}
	}

	uint32_t VirtualMachine::getRegister(RegisterKind reg) const noexcept
	{

		return registers[static_cast<std::uint32_t>(reg)];
	}
	uint32_t VirtualMachine::getRegister(int reg) const noexcept
	{

		return registers[static_cast<std::uint32_t>(reg)];
	}

	uint32_t VirtualMachine::getCurrentSourceLine() const noexcept
	{
		return registers[RegisterPC];
	}

	bool VirtualMachine::isError() const noexcept {
		if (errorstate == true)
		{
			return true;
		}

		return false;
	}
	void VirtualMachine::addInstruction(std::string opcode, const std::vector<std::string>& args)
	{
		Instruction instr{ opcode, args };
		program.push_back(instr);
	}
	void VirtualMachine::addInstructionLabel(const std::string& label, std::uint32_t instructionIndex)
	{
		instructionLabels[label] = instructionIndex;
	}
	void VirtualMachine::storeMemory(uint32_t address, const std::string& dataType, const std::string& value) {

		//Used CHATGPT for storing memory since I did not know how memory store worked.
		if (dataType == ".ascii" || dataType == ".asciiz") {
			if (address + value.size() < memory.size()) {
				for (size_t i = 0; i < value.size(); ++i) {
					memory[address + i] = static_cast<uint8_t>(value[i]);
				}
				if (dataType == ".asciiz") {
					memory[address + value.size()] = '\0';
				}
			}
		}
	}
	void VirtualMachine::addLines(int pc, int line)
	{
		lines[pc] = line;
	}
	void VirtualMachine::storeMemory(uint32_t address, const std::string& dataType, int32_t value)
	{
		//Used CHATGPT for storing memory since I did not know how memory store worked.
		if (dataType == ".byte") {
			if (address < memory.size()) {
				memory[address] = static_cast<uint8_t>(value);
			}
		}
		else if (dataType == ".half") {
			if (address + 1 < memory.size()) {
				memory[address] = static_cast<uint8_t>(value & 0xFF);
				memory[address + 1] = static_cast<uint8_t>((value >> 8) & 0xFF);
			}
		}
		else if (dataType == ".word") {
			if (address + 3 < memory.size()) {
				for (int i = 0; i < 4; ++i) {
					memory[address + i] = static_cast<uint8_t>((value >> (i * 8)) & 0xFF);
				}
			}
		}
		else {

			errorstate = true;
		}
	}
	void VirtualMachine::addMemoryLabel(const std::string& label, std::uint32_t memoryIndex)
	{
		memoryLabels[label] = memoryIndex;
	}
	void VirtualMachine::addConstants(const std::string& label, std::uint32_t constant)
	{
		workout[label] = constant;
	}

	std::string VirtualMachine::getError() const noexcept {
		if (isError())
		{
			return "Virtual machine is in an error state";
		}
		return "";
	}
	bool VirtualMachine::isValidMemoryAddress(int32_t address, uint8_t dataSize) const
	{
		//ChatGPT since I did not know how memory worked
		// Check for misaligned access
		if (address % dataSize != 0) {
			return false;
		}

		// Check if the address is within the bounds of the memory array
		if (address < 0 || static_cast<std::size_t>(address + dataSize) > memory.size()) {
			return false;
		}

		return true;
	}

	void VirtualMachine::step() {
		// Implement the logic for executing one instruction here.
		// Update memory, registers, program counter, and error state if necessary.
		// If the VM is in an error state, this method should have no effect.
		if (isError()) {
			// Do nothing if the virtual machine is in an error state
			return;
		}
		std::size_t instructionIndex = registers[32];

		if (instructionIndex >= program.size()) {
			// Handle invalid instruction index, e.g., set error state
			errorstate = true;
			return;
		}
		// Get the current instruction index from the $pc register (register 32)
		// Check if the instruction index is valid
		Instruction instr = program[instructionIndex];
		// Fetch and execute the instruction

		if (instr.opcode == "add")
		{
			auto label = workout.find(instr.reg[2]);
			if (label != workout.end())
			{
				int x = label->second;
				int op1 = registers[stringToRegisterKind(instr.reg[1])];
				int result = op1 + x;
				if ((result) > INT32_MAX)
				{
					errorstate = true;
					return;
				}
				registers[stringToRegisterKind(instr.reg[0])] = result;
			}
			else
			{
				int op1 = registers[stringToRegisterKind(instr.reg[1])];
				int op2 = 0;
				int result = 0;
				if (instr.reg[2][0] == '$')
				{
					int op2 = registers[stringToRegisterKind(instr.reg[2])];
					result = op1 + op2;
				}
				else
				{
					op2 = stoi(instr.reg[2]);
					result = op1 + op2;
				}
				if (result > INT32_MAX)
				{
					errorstate = true;
					return;
				}
				registers[stringToRegisterKind(instr.reg[0])] = result;
			}


		}
		else if (instr.opcode == "addu")
		{
			auto label = workout.find(instr.reg[2]);
			if (label != workout.end())
			{
				int x = label->second;
				int op1 = registers[stringToRegisterKind(instr.reg[1])];
				int result = op1 + x;
				registers[stringToRegisterKind(instr.reg[0])] = result;
			}
			else
			{
				int op1 = registers[stringToRegisterKind(instr.reg[1])];
				int op2 = 0;
				int result = 0;
				if (instr.reg[2][0] == '$')
				{
					int op2 = registers[stringToRegisterKind(instr.reg[2])];
					result = op1 + op2;
				}
				else
				{
					op2 = stoi(instr.reg[2]);
					result = op1 + op2;
				}

				registers[stringToRegisterKind(instr.reg[0])] = result;
			}
		}
		else if (instr.opcode == "sub")
		{
			auto label = workout.find(instr.reg[2]);
			if (label != workout.end())
			{
				int x = label->second;
				int op1 = registers[stringToRegisterKind(instr.reg[1])];
				int result = op1 - x;
				if ((result) > INT32_MAX)
				{
					errorstate = true;
					return;
				}
				registers[stringToRegisterKind(instr.reg[0])] = result;
			}
			else
			{
				int op1 = registers[stringToRegisterKind(instr.reg[1])];
				int op2 = 0;
				int result = 0;
				if (instr.reg[2][0] == '$')
				{
					int op2 = registers[stringToRegisterKind(instr.reg[2])];
					result = op1 - op2;
				}
				else
				{
					op2 = stoi(instr.reg[2]);
					result = op1 - op2;
				}
				if (result > INT32_MAX)
				{
					errorstate = true;
					return;
				}
				registers[stringToRegisterKind(instr.reg[0])] = result;
			}
		}
		else if (instr.opcode == "subu")
		{
			auto label = workout.find(instr.reg[2]);
			if (label != workout.end())
			{
				int x = label->second;
				int op1 = registers[stringToRegisterKind(instr.reg[1])];
				int result = op1 - x;
				registers[stringToRegisterKind(instr.reg[0])] = result;
			}
			else
			{
				int op1 = registers[stringToRegisterKind(instr.reg[1])];
				int op2 = 0;
				int result = 0;
				if (instr.reg[2][0] == '$')
				{
					int op2 = registers[stringToRegisterKind(instr.reg[2])];
					result = op1 - op2;
				}
				else
				{
					op2 = stoi(instr.reg[2]);
					result = op1 - op2;
				}
				registers[stringToRegisterKind(instr.reg[0])] = result;
			}
		}
		else if (instr.opcode == "mult")
		{
			int srcRegister1 = stringToRegisterKind(instr.reg[0]);

			int srcRegister2 = stringToRegisterKind(instr.reg[1]);

			int64_t op1 = static_cast<int64_t>(registers[srcRegister1]);
			int64_t op2 = static_cast<int64_t>(registers[srcRegister2]);
			int64_t result = op1 * op2;

			registers[RegisterHi] = static_cast<int32_t>(result >> 32);
			registers[RegisterLo] = static_cast<int32_t>(result & 0xFFFFFFFF);
		}
		else if (instr.opcode == "multu")
		{
			uint32_t srcRegister1 = stringToRegisterKind(instr.reg[0]);
			uint32_t srcRegister2 = stringToRegisterKind(instr.reg[1]);

			uint64_t op1 = static_cast<int64_t>(registers[srcRegister1]);
			uint64_t op2 = static_cast<int64_t>(registers[srcRegister2]);
			uint64_t result = op1 * op2;

			registers[RegisterHi] = static_cast<int32_t>(result >> 32);
			registers[RegisterLo] = static_cast<int32_t>(result & 0xFFFFFFFF);

		}
		else if (instr.opcode == "div")
		{
			int divisor = 0;
			int dividend = registers[stringToRegisterKind(instr.reg[0])];
			auto it = workout.find(instr.reg[1]);
			if (it != workout.end())
			{
				divisor = it->second;
			}
			else if (instr.reg[1][0] == '$')
			{
				divisor = registers[stringToRegisterKind(instr.reg[1])];
			}
			else
			{
				divisor = stoi(instr.reg[1]);
			}

			if (divisor != 0)
			{
				int quotient = dividend / divisor;
				int remainder = dividend % divisor;
				registers[RegisterLo] = quotient;
				registers[RegisterHi] = remainder;
			}
			else
			{
				return;
			}

		}
		else if (instr.opcode == "divu")
		{
			uint32_t dividend = registers[stringToRegisterKind(instr.reg[0])];
			uint32_t divisor = 0;
			auto it = workout.find(instr.reg[1]);
			if (it != workout.end())
			{
				divisor = it->second;
			}
			else if (instr.reg[1][0] == '$')
			{
				divisor = registers[stringToRegisterKind(instr.reg[1])];
			}
			else
			{
				divisor = stoi(instr.reg[1]);
			}
			if (divisor != 0)
			{
				uint32_t quotient = dividend / divisor;
				uint32_t remainder = dividend % divisor;
				registers[RegisterLo] = quotient;
				registers[RegisterHi] = remainder;
			}
			else
			{
				return;
			}
		}
		else if (instr.opcode == "and")
		{
			int32_t destRegister = stringToRegisterKind(instr.reg[0]);
			int32_t srcRegister1 = stringToRegisterKind(instr.reg[1]);
			auto it = workout.find(instr.reg[2]);
			if (it != workout.end())
			{
				int32_t x = it->second;
				registers[destRegister] = registers[srcRegister1] & x;

			}
			else
			{
				int32_t srcRegister2 = stringToRegisterKind(instr.reg[2]);
				registers[destRegister] = registers[srcRegister1] & registers[srcRegister2];
			}
		}
		else if (instr.opcode == "or")
		{
			int32_t destRegister = stringToRegisterKind(instr.reg[0]);
			int32_t srcRegister1 = stringToRegisterKind(instr.reg[1]);
			auto it = workout.find(instr.reg[2]);
			if (it != workout.end())
			{
				int32_t x = it->second;
				registers[destRegister] = registers[srcRegister1] | x;

			}
			else
			{
				int32_t srcRegister2 = stringToRegisterKind(instr.reg[2]);
				registers[destRegister] = registers[srcRegister1] | registers[srcRegister2];
			}

		}
		else if (instr.opcode == "xor")
		{
			int32_t destRegister = stringToRegisterKind(instr.reg[0]);
			int32_t srcRegister1 = stringToRegisterKind(instr.reg[1]);
			auto it = workout.find(instr.reg[2]);
			if (it != workout.end())
			{
				int32_t x = it->second;
				registers[destRegister] = registers[srcRegister1] ^ x;

			}
			else
			{
				int32_t srcRegister2 = stringToRegisterKind(instr.reg[2]);
				registers[destRegister] = registers[srcRegister1] ^ registers[srcRegister2];
			}

		}
		else if (instr.opcode == "nor")
		{
			int32_t destRegister = stringToRegisterKind(instr.reg[0]);
			int32_t srcRegister1 = stringToRegisterKind(instr.reg[1]);
			auto it = workout.find(instr.reg[2]);
			if (it != workout.end())
			{
				int32_t x = it->second;
				registers[destRegister] = ~(registers[srcRegister1] | x);

			}
			else
			{
				int32_t srcRegister2 = stringToRegisterKind(instr.reg[2]);
				registers[destRegister] = ~(registers[srcRegister1] | registers[srcRegister2]);
			}

		}
		else if (instr.opcode == "not")
		{
			int32_t destRegister = stringToRegisterKind(instr.reg[0]);
			auto it = workout.find(instr.reg[1]);
			if (it != workout.end())
			{
				int x = it->second;
				registers[destRegister] = ~x;
			}
			else
			{
				int32_t srcRegister = stringToRegisterKind(instr.reg[1]);

				registers[destRegister] = ~registers[srcRegister];
			}



		}
		else if (instr.opcode == "j")
		{
			auto it = instructionLabels.find(instr.reg[0]);
			if (it != instructionLabels.end())
			{
				registers[32] = it->second;
				return;
			}
			else
			{
				errorstate = true;
			}

		}
		else if (instr.opcode == "beq")
		{
			int srcreg1 = registers[stringToRegisterKind(instr.reg[0])];
			int srcreg2 = registers[stringToRegisterKind(instr.reg[1])];
			if (srcreg1 == srcreg2)
			{
				auto it = instructionLabels.find(instr.reg[2]);
				if (it != instructionLabels.end())
				{
					registers[32] = it->second;
					return;
				}
				else
				{
					errorstate = true;
				}
			}

		}
		else if (instr.opcode == "bne")
		{
			int srcreg1 = registers[stringToRegisterKind(instr.reg[0])];
			int srcreg2 = registers[stringToRegisterKind(instr.reg[1])];
			if (srcreg1 != srcreg2)
			{
				auto it = instructionLabels.find(instr.reg[2]);
				if (it != instructionLabels.end())
				{
					registers[32] = it->second;
					return;
				}
				else
				{
					errorstate = true;
				}
			}

		}
		else if (instr.opcode == "blt")
		{
			int srcreg1 = registers[stringToRegisterKind(instr.reg[0])];
			int srcreg2 = registers[stringToRegisterKind(instr.reg[1])];
			if (srcreg1 < srcreg2)
			{
				auto it = instructionLabels.find(instr.reg[2]);
				if (it != instructionLabels.end())
				{
					registers[32] = it->second;
					return;
				}
				else
				{
					errorstate = true;
					return;
				}
			}

		}
		else if (instr.opcode == "ble")
		{
			int srcreg1 = registers[stringToRegisterKind(instr.reg[0])];
			int srcreg2 = registers[stringToRegisterKind(instr.reg[1])];
			if (srcreg1 <= srcreg2)
			{
				auto it = instructionLabels.find(instr.reg[2]);
				if (it != instructionLabels.end())
				{
					registers[32] = it->second;
					return;
				}
				else
				{
					errorstate = true;
					return;
				}
			}

		}
		else if (instr.opcode == "bgt")
		{
			int srcreg1 = registers[stringToRegisterKind(instr.reg[0])];
			int srcreg2 = registers[stringToRegisterKind(instr.reg[1])];
			if (srcreg1 > srcreg2)
			{
				auto it = instructionLabels.find(instr.reg[2]);
				if (it != instructionLabels.end())
				{
					registers[32] = it->second;
					return;
				}
				else
				{
					errorstate = true;
					return;
				}
			}

		}
		else if (instr.opcode == "bge")
		{
			int srcreg1 = registers[stringToRegisterKind(instr.reg[0])];
			int srcreg2 = registers[stringToRegisterKind(instr.reg[1])];
			if (srcreg1 >= srcreg2)
			{
				auto it = instructionLabels.find(instr.reg[2]);
				if (it != instructionLabels.end())
				{
					registers[32] = it->second;
					return;
				}
				else
				{
					errorstate = true;
					return;
				}
			}

		}
		else if (instr.opcode == "move")
		{

			registers[stringToRegisterKind(instr.reg[0])] = registers[stringToRegisterKind(instr.reg[1])];

		}
		else if (instr.opcode == "mflo")
		{

			registers[stringToRegisterKind(instr.reg[0])] = registers[stringToRegisterKind("$lo")];

		}
		else if (instr.opcode == "mfhi")
		{

			registers[stringToRegisterKind(instr.reg[0])] = registers[stringToRegisterKind("$hi")];

		}
		else if (instr.opcode == "li")
		{
			int das = 0;
			auto labelIter = workout.find(instr.reg[1]);
			if (labelIter != workout.end())
			{
				// Base is a label, use the address associated with the label
				das = labelIter->second;
				if (das > INT32_MAX)
				{
					errorstate = true;
					return;
				}
			}
			else
			{
				das = stod(instr.reg[1]);
				if (das > INT32_MAX)
				{
					errorstate = true;
					return;
				}
			}
			registers[stringToRegisterKind(instr.reg[0])] = das;

		}
		else if (instr.opcode == "lw")
		{

			int32_t address = 0;

			if (instr.reg.size() == 3)
			{
				auto labelIter = memoryLabels.find(instr.reg[2]);
				if (labelIter != memoryLabels.end()) {
					// Base is a label, use the address associated with the label
					int offset = stod(instr.reg[1]);
					address = offset + static_cast<int32_t>(labelIter->second);
				}
				else {
					// Base is not a label, use it as a register index
					int baseRegister = stringToRegisterKind(instr.reg[2]);
					int offset = stod(instr.reg[1]);
					address = registers[baseRegister] + offset;
				}
				if (isValidMemoryAddress(address, 4))
				{
					int32_t signed_value = *reinterpret_cast<int32_t*>(&memory[address]);
					registers[stringToRegisterKind(instr.reg[0])] = static_cast<int32_t>(signed_value);
				}
				else
				{
					errorstate = true;
				}
			}
			else if (instr.reg.size() == 2)
			{
				auto labelIter = memoryLabels.find(instr.reg[1]);
				if (labelIter != memoryLabels.end())
				{
					address = static_cast<int32_t>(labelIter->second);
				}
				else if (instr.reg[1] == "0")
				{
					address = 0;
				}
				else
				{

					int baseRegister = stringToRegisterKind(instr.reg[1]);
					address = registers[baseRegister];
				}
				if (isValidMemoryAddress(address, 4))
				{
					int32_t signed_value = *reinterpret_cast<int32_t*>(&memory[address]);
					registers[stringToRegisterKind(instr.reg[0])] = static_cast<int32_t>(signed_value);
				}
				else {
					errorstate = true;
				}
			}
		}
		else if (instr.opcode == "la")
		{

			int32_t address = 0;

			if (instr.reg.size() == 3)
			{
				auto labelIter = memoryLabels.find(instr.reg[2]);
				if (labelIter != memoryLabels.end()) {
					// Base is a label, use the address associated with the label
					int offset = stod(instr.reg[1]);
					address = offset + static_cast<int32_t>(labelIter->second);
				}
				else
				{
					// Base is not a label, use it as a register index
					int baseRegister = stringToRegisterKind(instr.reg[2]);
					int offset = stod(instr.reg[1]);
					address = registers[baseRegister] + offset;
				}
				if (isValidMemoryAddress(address, 4))
				{
					registers[stringToRegisterKind(instr.reg[0])] = address;
				}
				else
				{
					errorstate = true;
				}
			}
			else if (instr.reg.size() == 2)
			{
				auto labelIter = memoryLabels.find(instr.reg[1]);
				if (labelIter != memoryLabels.end())
				{
					address = static_cast<int32_t>(labelIter->second);
				}
				else if (instr.reg[1] == "0")
				{
					address = 0;
				}
				else
				{

					int baseRegister = stringToRegisterKind(instr.reg[1]);
					address = registers[baseRegister];
				}
				if (isValidMemoryAddress(address, 4))
				{
					registers[stringToRegisterKind(instr.reg[0])] = address;
				}
				else {
					errorstate = true;
				}
			}
		}
		else if (instr.opcode == "sw")
		{

			int32_t address = 0;;

			if (instr.reg.size() == 3)
			{
				auto labelIter = memoryLabels.find(instr.reg[2]);
				if (labelIter != memoryLabels.end()) {
					// Base is a label, use the address associated with the label
					int offset = stod(instr.reg[1]);
					address = offset + static_cast<int32_t>(labelIter->second);
				}
				else {
					// Base is not a label, use it as a register index
					int baseRegister = stringToRegisterKind(instr.reg[2]);
					int offset = stod(instr.reg[1]);
					address = registers[baseRegister] + offset;
				}
				if (isValidMemoryAddress(address, 4))
				{
					*reinterpret_cast<int32_t*>(&memory[address]) = registers[stringToRegisterKind(instr.reg[0])];
				}
				else {
					registers[RegisterPC] = program.size();
					errorstate = true;
				}
			}
			else if (instr.reg.size() == 2)
			{
				auto labelIter = memoryLabels.find(instr.reg[1]);
				if (labelIter != memoryLabels.end())
				{
					address = static_cast<int32_t>(labelIter->second);
				}
				else if (instr.reg[1] == "0")
				{
					address = 0;
				}
				else
				{
					int baseRegister = stringToRegisterKind(instr.reg[1]);
					address = registers[baseRegister];
				}
				if (isValidMemoryAddress(address, 4))
				{
					*reinterpret_cast<int32_t*>(&memory[address]) = registers[stringToRegisterKind(instr.reg[0])];
				}
				else
				{
					errorstate = true;
				}
			}
		}
		else if (instr.opcode == "nop")
		{
			registers[32] += 1;
			return;
		}


		registers[32] += 1;
	}
}
