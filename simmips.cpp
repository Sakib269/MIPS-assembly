#include <iostream>
#include <string>
#include <iomanip>
#include "VirtualMachine.hpp"
#include "Parser.hpp"
#include "Token.hpp"
#include "Lexer.hpp"



int main(int argc, char* argv[])
{
	if (argc != 2) {
		std::cerr << "Error: Invalid number of arguments. Please provide a single file name." << std::endl;
		return EXIT_FAILURE;
	}
}