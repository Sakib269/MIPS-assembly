#include <iostream>
#include <string>
#include <iomanip>
#include <fstream>
#include "VirtualMachine.hpp"
#include "Parser.hpp"
#include "Token.hpp"
#include "Lexer.hpp"
std::map<std::string, simmips::RegisterKind> registerMap =
{
{"$0", simmips::RegisterKind::Register00},
{"$1", simmips::RegisterKind::Register01},
{"$2", simmips::RegisterKind::Register02},
{"$3", simmips::RegisterKind::Register03},
{"$4", simmips::RegisterKind::Register04},
{"$5", simmips::RegisterKind::Register05},
{"$6", simmips::RegisterKind::Register06},
{"$7", simmips::RegisterKind::Register07},
{"$8", simmips::RegisterKind::Register08},
{"$9", simmips::RegisterKind::Register09},
{"$10", simmips::RegisterKind::Register10},
{"$11", simmips::RegisterKind::Register11},
{"$12", simmips::RegisterKind::Register12},
{"$13", simmips::RegisterKind::Register13},
{"$14", simmips::RegisterKind::Register14},
{"$15", simmips::RegisterKind::Register15},
{"$16", simmips::RegisterKind::Register16},
{"$17", simmips::RegisterKind::Register17},
{"$18", simmips::RegisterKind::Register18},
{"$19", simmips::RegisterKind::Register19},
{"$20", simmips::RegisterKind::Register20},
{"$21", simmips::RegisterKind::Register21},
{"$22", simmips::RegisterKind::Register22},
{"$23", simmips::RegisterKind::Register23},
{"$24", simmips::RegisterKind::Register24},
{"$25", simmips::RegisterKind::Register25},
{"$26", simmips::RegisterKind::Register26},
{"$27", simmips::RegisterKind::Register27},
{"$28", simmips::RegisterKind::Register28},
{"$29", simmips::RegisterKind::Register29},
{"$30", simmips::RegisterKind::Register30},
{"$31", simmips::RegisterKind::Register31},
{"$zero", simmips::RegisterKind::Register00},
{"$at", simmips::RegisterKind::Register01},
{"$v0", simmips::RegisterKind::Register02},
{"$v1", simmips::RegisterKind::Register03},
{"$a0",simmips::RegisterKind::Register04},
{"$a1", simmips::RegisterKind::Register05},
{"$a2", simmips::RegisterKind::Register06},
{"$a3", simmips::RegisterKind::Register07},
{"$t0", simmips::RegisterKind::Register08},
{"$t1", simmips::RegisterKind::Register09},
{"$t2", simmips::RegisterKind::Register10},
{"$t3", simmips::RegisterKind::Register11},
{"$t4", simmips::RegisterKind::Register12},
{"$t5", simmips::RegisterKind::Register13},
{"$t6", simmips::RegisterKind::Register14},
{"$t7", simmips::RegisterKind::Register15},
{"$s0", simmips::RegisterKind::Register16},
{"$s1", simmips::RegisterKind::Register17},
{"$s2", simmips::RegisterKind::Register18},
{"$s3", simmips::RegisterKind::Register19},
{"$s4", simmips::RegisterKind::Register20},
{"$s5", simmips::RegisterKind::Register21},
{"$s6", simmips::RegisterKind::Register22},
{"$s7", simmips::RegisterKind::Register23},
{"$t8", simmips::RegisterKind::Register24},
{"$t9", simmips::RegisterKind::Register25},
{"$k0", simmips::RegisterKind::Register26},
{"$k1",simmips::RegisterKind::Register27},
{"$gp", simmips::RegisterKind::Register28},
{"$sp", simmips::RegisterKind::Register29},
{"$fp", simmips::RegisterKind::Register30},
{"$ra",simmips::RegisterKind::Register31},
{"$pc",simmips::RegisterKind::RegisterPC},
{"$hi",simmips::RegisterKind::RegisterHi},
{"$lo",simmips::RegisterKind::RegisterLo}
};
simmips::RegisterKind stringToRegisterKind(const std::string& str) {
	auto it = registerMap.find(str);
	if (it != registerMap.end()) {
		return it->second;
	}
	throw std::runtime_error("Invalid register string");
}
int main(int argc, char* argv[]) {
	if (argc != 2) {
		std::cerr << "Error: Invalid number of arguments. Please provide a single file name." << std::endl;
		return EXIT_FAILURE;
	}

	std::string filename = argv[1];
	simmips::VirtualMachine vm;
	simmips::ParseError error;
	std::ifstream input_file(filename);
	if (!input_file)
	{
		std::cerr << "Error: Unable to open input file: " << filename << std::endl;
		return EXIT_FAILURE;
	}
	// Process the file and run your simulation or REPL
	// ...
	simmips::TokenList tokens = simmips::tokenize(input_file);
	error = simmips::parseVM(tokens).first;
	if (error.operator bool() == true)
	{
		std::cerr << error.message() << std::endl;
		return EXIT_FAILURE;
	}
	vm = simmips::parseVM(tokens).second;
	std::string command;
	while (true) {
		std::cout << "simmips> ";
		std::getline(std::cin, command);

		if (command == "quit") 
		{
			return EXIT_SUCCESS;
		}
		else if (command.substr(0, 6) == "print ") {
			std::string arg = command.substr(6);
			if (arg[0] == '$') {
				if (stringToRegisterKind(arg.substr(1)) == false) 
				{
					std::cerr << "Invalid register." << std::endl;
				}
				simmips:: RegisterKind regKind = stringToRegisterKind(arg.substr(1));
				int32_t regValue = vm.getRegister(regKind);
				std::cout << "0x" << std::hex << std::setw(8) << std::setfill('0') << regValue << std::endl;
			}
			else if (arg[0] == '&') {
				int32_t addr = std::stoi(arg.substr(1), nullptr, 16);
				uint8_t byteValue = vm.getMemoryByte(addr);
				std::cout << "0x" << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(byteValue) << std::endl;
			}
			else {
				std::cerr << "Invalid print command." << std::endl;
			}
		}
		else if (command == "step") {
			// Implement the step functionality using your VirtualMachine class
			if (vm.isError())
			{
				std::string errorStatus = vm.getError();
				std::cerr << errorStatus << std::endl;
			}
			vm.step();
			if (vm.isError())
			{
				std::string errorStatus = vm.getError();
				std::cerr << errorStatus << std::endl;
			}
			int32_t regValue = vm.getRegister(simmips::RegisterPC);
			std::cout << "0x" << std::hex << std::setw(8) << std::setfill('0') << regValue << std::endl;	
		}
		else if (command == "status") {
			// Implement the status functionality using your VirtualMachine class
			std::string errorStatus = vm.getError();
			if (!errorStatus.empty())
			{
				std::cerr << errorStatus << std::endl;
			}
			else 
			{
				std::cerr << "" << std::endl;
			}

		}
		else 
		{
			std::cerr << "Error: Invalid command." << std::endl;
		}

	}
	return EXIT_SUCCESS;
}