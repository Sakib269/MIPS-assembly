#include "Parser.hpp"
#include <string>
#include <iostream>
#include <algorithm>
#include <cwctype>
#include <vector>


using namespace std;
namespace simmips
{
	extern std::vector<std::string> var;
	extern std::vector<std::string> val;
	extern std::vector<std::string> labels;
	extern std::vector<std::string> args;
	extern std::map<std::string, std::uint32_t> constants;
	enum StateType { DECLARATION, CHOICE, CONSTANT, LABEL, LAYOUT, HALT, DATA, ARITWO, ARITHREE, DIV, LOGICAL, MOVE, NOP, CONTROL, ERR };
	void ParseError::set(const std::string& message)
	{
		// Set the error message.
		error_message = message;
	}

	ParseError::operator bool() const noexcept
	{
		if (!error_message.empty())
		{
			return true;
		}
		return false;
	}

	std::string ParseError::message()
	{
		// Return the error message if one is set.
		return error_message;
	}
	bool isOp(const std::string& str)
	{
		static const std::string ops = "+-*/()";
		return ops.find(str) != std::string::npos;
	}
	bool isNumber(const std::string& s)
	{
		return !s.empty() && std::all_of(s.begin(), s.end(), ::isdigit);
	}
	bool isAlphaNumeric(const std::string& str)
	{
		auto it = std::find_if(str.begin(), str.end(), [](char const& c)
			{
				return !isalnum(c);
			});

		return it == str.end();
	}
	bool isDigit(const std::string& str)
	{
		auto it = std::find_if(str.begin(), str.end(), [](char const& c)
			{
				return !isdigit(c);
			});

		return it == str.end();
	}
	bool isAlpha(const std::string& str)
	{
		auto it = std::find_if(str.begin(), str.end(), [](char const& c)
			{
				return !isalpha(c);
			});

		return it == str.end();
	}

	bool is_int_layout(const TokenList::const_iterator& it)
	{
		if ((it->value() == ".word" || it->value() == ".half" || it->value() == ".byte" || it->value() == ".space")) {
			return true;
		}
		return false;
	}
	bool is_string_layout(const TokenList::const_iterator& it)
	{
		if ((it->value() == ".ascii" || it->value() == ".asciiz"))
		{
			return true;
		}
		return false;
	}
	bool is_label2(const TokenList::const_iterator& it) {
		const Token& token = *it;

		// Check if the token is an identifier
		if (token.type() != simmips::TokenType::STRING) {
			return false;
		}

		const std::string& identifier = token.value();
		if (!isalpha(it->value()[0])) {
			return false;
		}
		// Check that all characters in the identifier are either digits or alphabets
		for (char c : identifier.substr(0, identifier.size() - 1)) {
			if (!std::isalnum(c)) {
				return false;
			}
		}
		return true;
	}
	bool is_label(const TokenList::const_iterator& it, std::vector<std::string>& labels) {
		const Token& token = *it;

		// Check if the token is an identifier
		if (token.type() != simmips::TokenType::STRING) {
			return false;
		}

		const std::string& identifier = token.value();
		if (!isalpha(it->value()[0])) {
			return false;
		}

		// Check if the identifier ends with a colon
		if (identifier.empty() || identifier.back() != ':') {
			return false;
		}

		// Check that all characters in the identifier are either digits or alphabets
		for (char c : identifier.substr(0, identifier.size() - 1)) {
			if (!std::isalnum(c)) {
				return false;
			}
		}

		// Add the label to the vector if it meets the requirements
		labels.push_back(identifier.substr(0, identifier.size() - 1));

		return true;
	}
	bool is_immediate(string s)
	{
		if (s.empty()) {
			return false;
		}

		if (s[0] == '-' || s[0] == '+') {
			s = s.substr(1);
		}

		if (s[0] == '0' && s.size() > 1 && s[1] != 'x') {
			return false;
		}

		for (char c : s) {
			if (!isdigit(c)) {
				return false;
			}
		}

		return true;
	}
	bool is_constant(TokenList::const_iterator& it, const TokenList::const_iterator& end, std::vector<std::string>& var, std::vector<std::string>& val)
	{
		bool sign = false;

		if (it == end) {
			return false;
		}

		// Check that the first token is an alpha
		if (it->type() != TokenType::STRING) {
			return false;
		}

		// Check that the following tokens are alpha or digit until EQUAL is found
		if (!isalpha(it->value()[0]))
		{
			return false;
		}
		for (size_t i = 1; i < it->value().size(); i++)
		{
			if (!isalnum(it->value()[i]))
			{
				return false;
			}
		}
		var.push_back(it->value());
		it++;
		// Check that EQUAL is found
		if (it == end || it->type() != TokenType::EQUAL) {
			return false;
		}

		// Check that the following token is an integer
		++it;
		if (it->value()[0] == '+' || (it->value()[0] == '-'))
		{
			sign = true;
			for (size_t i = 1; i < it->value().size(); i++)
			{
				if (!isdigit(it->value()[i]))
				{
					return false;
				}
			}
		}
		if (sign == false)
		{
			for (size_t i = 0; i < it->value().size(); i++)
			{
				if (!isdigit(it->value()[i]))
				{
					return false;
				}
			}
		}

		val.push_back(it->value());
		// The token matches the constant format
		sign = false;
		return true;
	}
	bool inRange(double low, double high, double x)
	{
		return (low <= x && x <= high);
	}
	bool is_register(const TokenList::const_iterator& it) {
		vector<string> registers = { "$zero", "$at", "$v0", "$v1", "$a0", "$a1", "$a2", "$a3",
						   "$t0", "$t1", "$t2", "$t3", "$t4", "$t5", "$t6", "$t7",
						   "$s0", "$s1", "$s2", "$s3", "$s4", "$s5", "$s6", "$s7",
						   "$t8", "$t9", "$k0", "$k1", "$gp", "$sp", "$fp", "$ra",
						   "$f0", "$f1", "$f2", "$f3", "$f4", "$f5", "$f6", "$f7",
						   "$f8", "$f9", "$f10", "$f11", "$f12", "$f13", "$f14", "$f15",
						   "$f16", "$f17", "$f18", "$f19", "$f20", "$f21", "$f22", "$f23",
						   "$f24", "$f25", "$f26", "$f27", "$f28", "$f29", "$f30", "$f31",
						   "$0", "$1", "$2", "$3", "$4", "$5", "$6", "$7",
						   "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15",
						   "$16", "$17", "$18", "$19", "$20", "$21", "$22", "$23",
						   "$24", "$25", "$26", "$27", "$28", "$29", "$30", "$31",
						   "$fcsr", "$fir", "$fcc0", "$fcc1", "$fcc2", "$fcc3", "$f0.0", "$f0.1",
						   "$f1.0", "$f1.1", "$f2.0", "$f2.1", "$f3.0", "$f3.1", "$f4.0", "$f4.1",
						   "$f5.0", "$f5.1", "$f6.0", "$f6.1", "$f7.0", "$f7.1", "$f8.0", "$f8.1",
						   "$f9.0", "$f9.1", "$f10.0", "$f10.1", "$f11.0", "$f11.1", "$f12.0", "$f12.1",
						   "$f13.0", "$f13.1", "$f14.0", "$f14.1", "$f15.0", "$f15.1", "$f16.0", "$f16.1",
						   "$f17.0", "$f17.1", "$f18.0", "$f18.1", "$f19.0", "$f19.1", "$f20.0", "$f20.1",
						   "$f21.0", "$f21.1", "$f22.0", "$f22.1", "$f23.0", "$f23.1", "$f24.0", "$f24.1",
						   "$f25.0", "$f25.1", "$f26.0", "$f26.1", "$f27.0", "$f27.1", "$f28.0", "$f28." };
		for (string reg : registers) {
			if (it->value() == reg) {
				return true;
			}
		}
		return false;
	}
	bool is_offset(string s) {
		if (s.empty()) {
			return false;
		}

		size_t offset_start_pos = 0;
		size_t offset_end_pos = s.size();

		if (s[0] == '-') {
			offset_start_pos++;
		}

		for (size_t i = offset_start_pos; i < offset_end_pos; i++) {
			if (!isdigit(s[i])) {
				return false;
			}
		}

		return true;
	}

	bool is_load_or_store_function(const TokenList::const_iterator& it) {
		vector<string> load_functions = { "lw", "lb","lh", "li", "la", "sw", "sh", "sb" };
		for (string func : load_functions) {
			if (it->value() == func) {
				return true;
			}
		}
		return false;
	}
	bool is_logical_instruction(const TokenList::const_iterator& it) {
		vector<string> logical_instructions = { "and", "nor", "not", "or", "xor" };
		for (string inst : logical_instructions) {
			if (it->value() == inst) {
				return true;
			}
		}
		return false;
	}
	bool is_control(const TokenList::const_iterator& it) {
		vector<string> logical_instructions = { "j", "beq", "bne", "blt", "ble","bgt","bge" };
		for (string inst : logical_instructions) {
			if (it->value() == inst) {
				return true;
			}
		}
		return false;
	}
	bool is_arithmetic_three(const TokenList::const_iterator& it) {
		vector<string> logical_instructions = { "add", "addu", "sub", "subu", "mul","mulo","mulou","div","divu","rem","remu" };
		for (string inst : logical_instructions) {
			if (it->value() == inst) {
				return true;
			}
		}
		return false;
	}
	bool is_arithmetic_two(const TokenList::const_iterator& it) {
		vector<string> logical_instructions = { "mult", "multu", "div", "divu", "abs","neg","negu" };
		for (string inst : logical_instructions) {
			if (it->value() == inst) {
				return true;
			}
		}
		return false;
	}
	bool is_move(const TokenList::const_iterator& it) {
		vector<string> logical_instructions = { "move", "mfhi", "mflo", "mthi", "mtlo" };
		for (string inst : logical_instructions) {
			if (it->value() == inst) {
				return true;
			}
		}
		return false;
	}
	bool inRanges(signed low, signed high, double x)
	{
		return (low <= x && x <= high);
	}
	bool is_string_in_vector(const std::string& s, const std::vector<std::string>& vec)
	{
		return std::find(vec.begin(), vec.end(), s) != vec.end();
	}
	bool is_offset(const std::string& s) {
		// Check if the string is empty
		if (s.empty()) {
			return false;
		}

		// Check if the first character is a digit or a minus sign
		if (!std::isdigit(s[0]) && s[0] != '-') {
			return false;
		}

		// Check if the remaining characters are digits
		for (size_t i = 1; i < s.size(); i++) {
			if (!std::isdigit(s[i])) {
				return false;
			}
		}

		return true;
	}

	ParseError parse(const TokenList& tokens)
	{
		ParseError error;
		VirtualMachine vm;
		error = parseVM(tokens).first;
		return error;
	}
	std::pair<ParseError, VirtualMachine> parseVM(const TokenList& tokens)
	{
		ParseError error;
		VirtualMachine vm;
		bool sin = false;
		double k = 0;
		int conscount = 0;
		bool cons = false;
		bool found = false;
		bool text = false;
		bool data = false;
		std::string j = "";
		std::string temp = "";
		std::string templabel = "";
		string z = "";
		int p = 0;
		std::vector<std::string> var;
		std::vector<std::string> val;
		std::vector<std::string> labels;
		std::vector<std::string> args;
		std::uint32_t memoryAddress = 0;
		std::size_t instructionIndex = 0;
		if (tokens.empty()) {
			error.set("Error:1: No lines to parse");
			vm.getError();
			return std::pair<ParseError, VirtualMachine>(error, vm);
		}
		if (tokens.front().value() == ".data" || tokens.front().value() == ".text")
		{
			StateType state = DECLARATION;
			auto it = tokens.begin();
			do
			{

				switch (state)

				{
				case DECLARATION:
					if (it->type() == ERROR)
					{
						state = ERR;
						j = std::to_string(it->line());
						error.set("Error:" + j + ":" + " Invalid int value");
						return std::pair<ParseError, VirtualMachine>(error, vm);
						break;

					}
					if (it->value() == ".data")
					{
						data = true;
						it++;
					}
					if (it->value() == ".text")
					{
						it++;
						text = true;
						data = false;
					}
					if (it->type() == EOL)
					{
						it++;
						state = CHOICE;
						break;
					}
					else if (it->type() != EOL)
					{
						error.set("Error:2: No lines to parse");
						//return error;
						return std::pair<ParseError, VirtualMachine>(error, vm);
						vm.isError();
						state = ERR;
						break;
					}
					else if (it == tokens.end())
					{
						state = HALT;
						break;
					}
					else
					{
						state = ERR;
						break;
					}
					break;
				case CHOICE:
					if (it == tokens.end())
					{
						state = HALT;
						break;
					}
					if (it->type() == ERROR)
					{
						state = ERR;
						j = std::to_string(it->line());
						error.set("Error:" + j + ":" + " Invalid int value");
						//return error;
						return std::pair<ParseError, VirtualMachine>(error, vm);
						break;

					}
					if (it->value() == ".data" || it->value() == ".text")
					{
						state = DECLARATION;
						break;
					}

					if (is_label(it, labels))
					{
						if (it->value() == "main:" && text == false)
						{
							state = ERR;
							j = std::to_string(it->line());
							error.set("Error:" + j + ":" + " No .text found");
							//return error;
							return std::pair<ParseError, VirtualMachine>(error, vm);
							break;
						}
						if (it->value() == "main:")
						{
							instructionIndex = 0;
						}
						if (data == true)
						{
							templabel = it->value().substr(0, it->value().size() - 1);
						}
						if (text == true)
						{
							templabel = it->value().substr(0, it->value().size() - 1);
							vm.addInstructionLabel(templabel, instructionIndex);
							templabel.clear();
						}
						state = LABEL;
						it++;

						break;
					}
					if (is_int_layout(it) || is_string_layout(it))
					{
						state = LAYOUT;
						break;
					}
					if (is_load_or_store_function(it))
					{
						state = DATA;
						break;
					}
					if (is_arithmetic_two(it))
					{
						state = ARITWO;
						break;
					}
					if (is_arithmetic_three(it))
					{
						state = ARITHREE;
						break;
					}
					if (is_control(it))
					{
						state = CONTROL;
						break;
					}
					if (is_logical_instruction(it))
					{
						state = LOGICAL;
						break;
					}
					if (is_move(it))
					{
						state = MOVE;
						break;
					}
					if (it->value() == "nop")
					{
						state = NOP;
						break;
					}
					if (is_constant(it, tokens.end(), var, val))
					{
						state = CONSTANT;
						if (it->value() == "")
						{
							state = ERR;
							j = std::to_string(it->line());
							error.set("Error:" + j + ":" + " Invalid int value");
							//return error;
							return std::pair<ParseError, VirtualMachine>(error, vm);
							break;
						}
						it++;
						if (it->type() != EOL)
						{
							state = ERR;
							j = std::to_string(it->line());
							error.set("Error:" + j + ":" + " Invalid int value");
							//return error;
							return std::pair<ParseError, VirtualMachine>(error, vm);
							break;
						}
						p = stoi(val[conscount]);
						z = var[conscount];
						vm.addConstants(z, p);
						conscount++;
						break;
					}

					else if (!is_constant(it, tokens.end(), var, val) && (it->type() != EOL))
					{
						state = ERR;
						j = std::to_string(it->line());
						error.set("Error:" + j + ":" + " Invalid int value");
						//return error;
						return std::pair<ParseError, VirtualMachine>(error, vm);
						break;
					}
					else if (!is_label(it, labels) && (it->type() != EOL))
					{
						state = ERR;
						j = std::to_string(it->line());
						error.set("Error:" + j + ":" + " Invalid int value");
						//return error;
						return std::pair<ParseError, VirtualMachine>(error, vm);
						break;
					}
					else if (it->type() == EOL)
					{
						it++;
						state = CHOICE;
						break;
					}
					else if (std::next(it)->type() == EOL)
					{
						it++;
						it++;
					}
					else if (it->type() != EOL)
					{
						state = ERR;
						break;
					}
					break;
				case CONSTANT:
					if (it->type() == ERROR)
					{
						state = ERR;
						j = std::to_string(it->line());
						error.set("Error:" + j + ":" + " Invalid int value");
						//return error;
						return std::pair<ParseError, VirtualMachine>(error, vm);
						break;

					}
					if (it->value() == ".data" || it->value() == ".text")
					{
						state = DECLARATION;
						break;
					}
					if (it == tokens.end())
					{
						state = HALT;
						break;
					}
					if (is_int_layout(it) || is_string_layout(it))
					{
						state = LAYOUT;
						break;
					}
					if (is_constant(it, tokens.end(), var, val))
					{
						state = CONSTANT;
						if (it->value() == "")
						{
							state = ERR;
							j = std::to_string(it->line());
							error.set("Error:" + j + ":" + " Invalid int value");
							//return error;
							return std::pair<ParseError, VirtualMachine>(error, vm);
							break;
						}
						it++;
						if (it->type() != EOL)
						{
							state = ERR;
							j = std::to_string(it->line());
							error.set("Error:" + j + ":" + " Invalid int value");
							//return error;
							return std::pair<ParseError, VirtualMachine>(error, vm);
							break;
						}
						p = stoi(val[conscount]);
						z = var[conscount];
						vm.addConstants(z, p);
						conscount++;
						break;
					}
					if (is_label(it, labels))
					{
						state = LABEL;
						it++;
						break;
					}
					if (it != tokens.end() && it->type() == EOL && it != tokens.end())
					{
						state = CHOICE;
						it++;
						break;
					}
					else if (std::next(it)->type() == EOL)
					{
						it++;
						it++;
					}
					else if (it->type() != EOL)
					{
						state = ERR;
						break;

					}
					break;
				case LABEL:
					if (it->type() == ERROR)
					{
						state = ERR;
						j = std::to_string(it->line());
						error.set("Error:" + j + ":" + " Invalid int value");
						//return error;
						return std::pair<ParseError, VirtualMachine>(error, vm);
						break;

					}
					if (it->value() == ".data" || it->value() == ".text")
					{
						state = DECLARATION;
						break;
					}
					if (it == tokens.end())
					{
						state = HALT;
						break;
					}
					if (is_label(it, labels))
					{
						state = LABEL;
						it++;
						break;
					}
					if (is_int_layout(it) || is_string_layout(it))
					{
						state = LAYOUT;
						break;
					}
					if (text == true && it != tokens.end())
					{
						state = CHOICE;
						break;
					}
					if (is_constant(it, tokens.end(), var, val))
					{
						state = CONSTANT;
						if (it->value() == "")
						{
							state = ERR;
							j = std::to_string(it->line());
							error.set("Error:" + j + ":" + " Invalid int value");
							//return error;
							return std::pair<ParseError, VirtualMachine>(error, vm);
							break;
						}
						it++;
						if (it->type() != EOL)
						{
							state = ERR;
							j = std::to_string(it->line());
							error.set("Error:" + j + ":" + " Invalid int value");
							//return error;
							return std::pair<ParseError, VirtualMachine>(error, vm);
							break;
						}
						p = stoi(val[conscount]);
						z = var[conscount];
						vm.addConstants(z, p);
						conscount++;
						break;
					}
					if (it != tokens.end() && it->type() == EOL)
					{
						state = CHOICE;
						it++;
						break;
					}

					if (!is_int_layout(it) || (!is_string_layout(it)))
					{
						state = ERR;
						j = std::to_string(it->line());
						error.set("Error:" + j + ":" + " Invalid int value");
						//return error;
						return std::pair<ParseError, VirtualMachine>(error, vm);
						break;
					}
					else if (std::next(it)->type() == EOL)
					{
						it++;
						it++;
					}
					else if (it->type() != EOL)
					{
						state = ERR;
						break;
					}
					break;
				case LAYOUT:


					if (it->type() == ERROR)
					{
						state = ERR;
						j = std::to_string(it->line());
						error.set("Error:" + j + ":" + " Invalid int value");
						//return error;
						return std::pair<ParseError, VirtualMachine>(error, vm);
						break;

					}
					if (it->value() == ".data" || it->value() == ".text")
					{
						state = DECLARATION;
						break;
					}
					if (it->value() == ".word")
					{
						do
						{
							it++;
							if (it->type() == EOL)
							{
								state = ERR;
								j = std::to_string(it->line());
								error.set("Error:" + j + ":" + " Invalid int value");
								//return error;
								return std::pair<ParseError, VirtualMachine>(error, vm);
								break;
							}
							else if (it->value() == "0")
							{
								vm.addMemoryLabel(templabel, memoryAddress);
								vm.storeMemory(memoryAddress, ".word", 0);
								memoryAddress += 4;
								it++;
								break;
							}
							else if (!isDigit(it->value()) && it->type() == STRING && it->value()[0] != '+' && it->value()[0] != '-')
							{
								for (size_t z = 0; z < var.size(); z++)
								{
									if (it->value() == var[z])
									{
										k = std::stod(val[z]);
										if (val[z][0] == '+' || val[z][0] == '-')
										{
											sin = true;
										}
										cons = true;
										found = true;
										break;
									}

								}
								if (found == false)
								{
									state = ERR;
									j = std::to_string(it->line());
									error.set("Error:" + j + ":" + " Invalid int value");
									//return error;
									return std::pair<ParseError, VirtualMachine>(error, vm);
									break;
								}
							}
							else if (it->value() == "" || !std::stod(it->value()) || it->type() != STRING)
							{
								state = ERR;
								j = std::to_string(it->line());
								error.set("Error:" + j + ":" + " Invalid int value");
								//return error;
								return std::pair<ParseError, VirtualMachine>(error, vm);
								break;
							}
							if (cons == true && sin == true)
							{
								if (!inRanges(-2147483648, 2147483647, k))
								{
									j = std::to_string(it->line());
									error.set("Error:" + j + ":" + " Invalid int value");
									state = ERR;
									return std::pair<ParseError, VirtualMachine>(error, vm);
									break;
								}
							}
							else if (cons == true && sin == false)
							{
								if (!inRange(0, 4294967295, k))
								{
									j = std::to_string(it->line());
									error.set("Error:" + j + ":" + " Invalid int value");
									state = ERR;
									return std::pair<ParseError, VirtualMachine>(error, vm);
									break;
								}
							}
							else if (it->value() == "" || !std::stod(it->value()) || it->type() != STRING)
							{
								state = ERR;
								j = std::to_string(it->line());
								error.set("Error:" + j + ":" + " Invalid int value");
								//return error;
								return std::pair<ParseError, VirtualMachine>(error, vm);
								break;
							}

							if (it->value()[0] == '+' || (it->value()[0] == '-'))
							{
								sin = true;
							}
							if (sin == true && cons == false)
							{
								k = std::stod(it->value());
								if (!inRanges(-2147483648, 2147483647, k))
								{
									j = std::to_string(it->line());
									error.set("Error:" + j + ":" + " Invalid int value");
									state = ERR;
									return std::pair<ParseError, VirtualMachine>(error, vm);
									break;
								}
							}
							else if (sin == false && cons == false)
							{
								k = std::stod(it->value());
								if (!inRange(0, 4294967295, k))
								{
									j = std::to_string(it->line());
									error.set("Error:" + j + ":" + " Invalid int value");
									state = ERR;
									return std::pair<ParseError, VirtualMachine>(error, vm);
									break;
								}
							}
							vm.addMemoryLabel(templabel, memoryAddress);
							vm.storeMemory(memoryAddress, ".word", k);
							memoryAddress += 4;
							templabel.clear();
							it++;
							cons = false;
							sin = false;
							found = false;
						} while (it->type() != EOL || it->type() == ERROR);
					}
					else if (it->value() == ".half")
					{
						do
						{
							it++;
							if (it->type() == EOL)
							{
								state = ERR;
								j = std::to_string(it->line());
								error.set("Error:" + j + ":" + " Invalid int value");
								//return error;
								return std::pair<ParseError, VirtualMachine>(error, vm);
								break;
							}
							else if (it->value() == "0")
							{
								vm.addMemoryLabel(templabel, memoryAddress);
								vm.storeMemory(memoryAddress, ".word", 0);
								memoryAddress += 2;
								it++;
								break;
							}
							else if (!isDigit(it->value()) && it->type() == STRING && it->value()[0] != '+' && it->value()[0] != '-')
							{
								for (size_t z = 0; z < var.size(); z++)
								{
									if (it->value() == var[z])
									{
										k = std::stod(val[z]);
										if (val[z][0] == '+' || val[z][0] == '-')
										{
											sin = true;
										}
										cons = true;
										found = true;
										break;
									}

								}
								if (found == false)
								{
									state = ERR;
									j = std::to_string(it->line());
									error.set("Error:" + j + ":" + " Invalid int value");
									//return error;
									return std::pair<ParseError, VirtualMachine>(error, vm);
									break;
								}
							}
							else if (it->value() == "" || !std::stod(it->value()) || it->type() != STRING)
							{
								state = ERR;
								j = std::to_string(it->line());
								error.set("Error:" + j + ":" + " Invalid int value");
								//return error;
								return std::pair<ParseError, VirtualMachine>(error, vm);
								break;
							}
							if (cons == true && sin == true)
							{
								if (!inRanges(-32768, 32767, k))
								{
									j = std::to_string(it->line());
									error.set("Error:" + j + ":" + " Invalid int value");
									state = ERR;
									return std::pair<ParseError, VirtualMachine>(error, vm);
									break;
								}
							}
							else if (cons == true && sin == false)
							{
								if (!inRange(0, 65535, k))
								{
									j = std::to_string(it->line());
									error.set("Error:" + j + ":" + " Invalid int value");
									state = ERR;
									break;
								}
							}
							else if (it->value() == "" || !std::stod(it->value()) || it->type() != STRING)
							{
								state = ERR;
								j = std::to_string(it->line());
								error.set("Error:" + j + ":" + " Invalid int value");
								//return error;
								return std::pair<ParseError, VirtualMachine>(error, vm);
								break;
							}

							if (it->value()[0] == '+' || (it->value()[0] == '-'))
							{
								sin = true;
							}
							if (sin == true && cons == false)
							{
								k = std::stod(it->value());
								if (!inRanges(-32768, 32767, k))
								{
									j = std::to_string(it->line());
									error.set("Error:" + j + ":" + " Invalid int value");
									state = ERR;
									return std::pair<ParseError, VirtualMachine>(error, vm);
									break;
								}
							}
							else if (sin == false && cons == false)
							{
								k = std::stod(it->value());
								if (!inRange(0, 65535, k))
								{
									j = std::to_string(it->line());
									error.set("Error:" + j + ":" + " Invalid int value");
									state = ERR;
									return std::pair<ParseError, VirtualMachine>(error, vm);
									break;
								}
							}
							vm.addMemoryLabel(templabel, memoryAddress);
							vm.storeMemory(memoryAddress, ".half", k);
							memoryAddress += 2;
							templabel.clear();
							it++;
							cons = false;
							sin = false;
							found = false;
						} while (it->type() != EOL || it->type() == ERROR);
					}
					else if (it->value() == ".byte")
					{
						do
						{

							it++;
							if (it->type() == EOL)
							{
								state = ERR;
								j = std::to_string(it->line());
								error.set("Error:" + j + ":" + " Invalid int value");
								//return error;
								return std::pair<ParseError, VirtualMachine>(error, vm);
								break;
							}
							else if (it->value() == "0")
							{
								vm.addMemoryLabel(templabel, memoryAddress);
								vm.storeMemory(memoryAddress, ".word", 0);
								memoryAddress += 1;
								it++;
								break;
							}
							else if (!isDigit(it->value()) && it->type() == STRING && it->value()[0] != '+' && it->value()[0] != '-')
							{
								for (size_t z = 0; z < var.size(); z++)
								{
									if (it->value() == var[z])
									{
										k = std::stod(val[z]);
										if (val[z][0] == '+' || val[z][0] == '-')
										{
											sin = true;
										}
										cons = true;
										found = true;
										break;
									}

								}
								if (found == false)
								{
									state = ERR;
									j = std::to_string(it->line());
									error.set("Error:" + j + ":" + " Invalid int value");
									//return error;
									return std::pair<ParseError, VirtualMachine>(error, vm);
									break;
								}
							}
							else if (it->value() == "" || !std::stod(it->value()) || it->type() != STRING)
							{
								state = ERR;
								j = std::to_string(it->line());
								error.set("Error:" + j + ":" + " Invalid int value");
								//return error;
								return std::pair<ParseError, VirtualMachine>(error, vm);
								break;
							}
							if (cons == true && sin == true)
							{
								if (!inRanges(-128, 127, k))
								{
									j = std::to_string(it->line());
									error.set("Error:" + j + ":" + " Invalid int value");
									state = ERR;
									break;
								}
							}
							else if (cons == true && sin == false)
							{
								if (!inRange(0, 250, k))
								{
									j = std::to_string(it->line());
									error.set("Error:" + j + ":" + " Invalid int value");
									state = ERR;
									break;
								}
							}
							else if (it->value() == "" || !std::stod(it->value()) || it->type() != STRING)
							{
								state = ERR;
								j = std::to_string(it->line());
								error.set("Error:" + j + ":" + " Invalid int value");
								//return error;
								return std::pair<ParseError, VirtualMachine>(error, vm);
								break;
							}

							if (it->value()[0] == '+' || (it->value()[0] == '-'))
							{
								sin = true;
							}
							if (sin == true && cons == false)
							{
								k = std::stod(it->value());
								if (!inRanges(-128, 127, k))
								{
									j = std::to_string(it->line());
									error.set("Error:" + j + ":" + " Invalid int value");
									state = ERR;
									return std::pair<ParseError, VirtualMachine>(error, vm);
									break;
								}
							}
							else if (sin == false && cons == false)
							{
								k = std::stod(it->value());
								if (!inRange(0, 250, k))
								{
									j = std::to_string(it->line());
									error.set("Error:" + j + ":" + " Invalid int value");
									state = ERR;
									return std::pair<ParseError, VirtualMachine>(error, vm);
									break;
								}
							}
							vm.addMemoryLabel(templabel, memoryAddress);
							vm.storeMemory(memoryAddress, ".byte", k);
							memoryAddress += 1;
							templabel.clear();
							it++;
							cons = false;
							sin = false;
							found = false;
						} while (it->type() != EOL || it->type() == ERROR);
					}
					else if (it->value() == ".space")
					{
						do
						{
							it++;
							if (it->type() == EOL)
							{
								state = ERR;
								j = std::to_string(it->line());
								error.set("Error:" + j + ":" + " Invalid int value");
								//return error;
								return std::pair<ParseError, VirtualMachine>(error, vm);
								break;
							}
							else if (it->value() == "0")
							{
								it++;
								break;
							}
							else if (!isDigit(it->value()) && it->type() == STRING && it->value()[0] != '+' && it->value()[0] != '-')
							{
								for (size_t z = 0; z < var.size(); z++)
								{
									if (it->value() == var[z])
									{
										k = std::stod(val[z]);
										if (val[z][0] == '+' || val[z][0] == '-')
										{
											sin = true;
										}
										cons = true;
										found = true;
										break;
									}

								}
								if (found == false)
								{
									state = ERR;
									j = std::to_string(it->line());
									error.set("Error:" + j + ":" + " Invalid int value");
									//return error;
									return std::pair<ParseError, VirtualMachine>(error, vm);
									break;
								}
							}
							else if (it->value() == "" || !std::stod(it->value()) || it->type() != STRING)
							{
								state = ERR;
								j = std::to_string(it->line());
								error.set("Error:" + j + ":" + " Invalid int value");
								//return error;
								return std::pair<ParseError, VirtualMachine>(error, vm);
								break;
							}
							if (k < 0)
							{
								state = ERR;
								j = std::to_string(it->line());
								error.set("Error:" + j + ":" + " Invalid int value");
								//return error;
								return std::pair<ParseError, VirtualMachine>(error, vm);
								break;
							}
							if (cons == true && sin == true)
							{
								if (!inRanges(-2147483648, 2147483647, k))
								{
									j = std::to_string(it->line());
									error.set("Error:" + j + ":" + " Invalid int value");
									state = ERR;
									return std::pair<ParseError, VirtualMachine>(error, vm);
									break;
								}
							}
							else if (cons == true && sin == false)
							{
								if (!inRange(0, 4294967295, k))
								{
									j = std::to_string(it->line());
									error.set("Error:" + j + ":" + " Invalid int value");
									state = ERR;
									return std::pair<ParseError, VirtualMachine>(error, vm);
									break;
								}
							}
							else if (it->value() == "" || !std::stod(it->value()) || it->type() != STRING)
							{
								state = ERR;
								j = std::to_string(it->line());
								error.set("Error:" + j + ":" + " Invalid int value");
								//return error;
								return std::pair<ParseError, VirtualMachine>(error, vm);
								break;
							}

							if (it->value()[0] == '+' || (it->value()[0] == '-'))
							{
								sin = true;
							}
							if (sin == true && cons == false)
							{
								k = std::stod(it->value());
								if (k < 0)
								{
									state = ERR;
									j = std::to_string(it->line());
									error.set("Error:" + j + ":" + " Invalid int value");
									//return error;
									return std::pair<ParseError, VirtualMachine>(error, vm);
									break;
								}
								if (!inRanges(-2147483648, 2147483647, k))
								{
									j = std::to_string(it->line());
									error.set("Error:" + j + ":" + " Invalid int value");
									state = ERR;
									return std::pair<ParseError, VirtualMachine>(error, vm);
									break;
								}
							}
							else if (sin == false && cons == false)
							{
								k = std::stod(it->value());
								if (k < 0)
								{
									state = ERR;
									j = std::to_string(it->line());
									error.set("Error:" + j + ":" + " Invalid int value");
									//return error;
									return std::pair<ParseError, VirtualMachine>(error, vm);
									break;
								}
								if (!inRange(0, 4294967295, k))
								{
									j = std::to_string(it->line());
									error.set("Error:" + j + ":" + " Invalid int value");
									state = ERR;
									return std::pair<ParseError, VirtualMachine>(error, vm);
									break;
								}
							}
							vm.addMemoryLabel(templabel, memoryAddress);
							//vm.storeMemory(memoryAddress, ".byte", k);
							memoryAddress += k;
							templabel.clear();
							it++;
							cons = false;
							sin = false;
							found = false;
						} while (it->type() != EOL || it->type() == ERROR);
					}
					else if (it->value() == ".ascii")
					{
						it++;
						if (it->type() != STRING_DELIM)
						{
							j = std::to_string(it->line());
							error.set("Error:" + j + ":" + " Invalid int value");
							state = ERR;
							return std::pair<ParseError, VirtualMachine>(error, vm);
							break;
						}
						it++;
						if (it->type() != STRING || it->type() == ERROR)
						{
							j = std::to_string(it->line());
							error.set("Error:" + j + ":" + " Invalid int value");
							state = ERR;
							return std::pair<ParseError, VirtualMachine>(error, vm);
							break;
						}
						vm.addMemoryLabel(templabel, memoryAddress);
						vm.storeMemory(memoryAddress, ".ascii", it->value());
						memoryAddress += it->value().size();
						templabel.clear();
						it++;
						if (it->type() != STRING_DELIM || it->type() == ERROR)
						{
							j = std::to_string(it->line());
							error.set("Error:" + j + ":" + " Invalid int value");
							state = ERR;
							return std::pair<ParseError, VirtualMachine>(error, vm);
							break;
						}
						it++;

						if (it->type() != EOL || it->type() == ERROR)
						{
							j = std::to_string(it->line());
							error.set("Error:" + j + ":" + " Invalid int value");
							state = ERR;
							return std::pair<ParseError, VirtualMachine>(error, vm);
							break;
						}
						break;
					}
					else if (it->value() == ".asciiz")
					{
						it++;
						if (it->type() != STRING_DELIM)
						{
							j = std::to_string(it->line());
							error.set("Error:" + j + ":" + " Invalid int value");
							state = ERR;
							return std::pair<ParseError, VirtualMachine>(error, vm);
							break;
						}
						it++;
						if (it->type() != STRING)
						{
							j = std::to_string(it->line());
							error.set("Error:" + j + ":" + " Invalid int value");
							state = ERR;
							return std::pair<ParseError, VirtualMachine>(error, vm);
							break;
						}
						vm.addMemoryLabel(templabel, memoryAddress);
						vm.storeMemory(memoryAddress, ".asciiz", it->value());
						memoryAddress += it->value().size() + 1;
						templabel.clear();
						it++;
						if (it->type() != STRING_DELIM || it->type() == ERROR)
						{
							j = std::to_string(it->line());
							error.set("Error:" + j + ":" + " Invalid int value");
							state = ERR;
							return std::pair<ParseError, VirtualMachine>(error, vm);
							break;
						}
						it++;
						vm.addMemoryLabel(templabel, memoryAddress);
						if (it->type() != EOL)
						{
							j = std::to_string(it->line());
							error.set("Error:" + j + ":" + " Invalid int value");
							state = ERR;
							return std::pair<ParseError, VirtualMachine>(error, vm);
							break;
						}

						break;
					}
					if (state == ERR)
					{
						break;
					}
					if (it != tokens.end() && it->type() == EOL)
					{
						state = CHOICE;
						it++;
						break;
					}
					else if (it->type() == SEP)
					{
						it++;
						if (it->type() == EOL)
						{
							j = std::to_string(it->line());
							error.set("Error:" + j + ":" + " Invalid int value");
							state = ERR;
							return std::pair<ParseError, VirtualMachine>(error, vm);
							break;

						}
					}
					else if (it->value() == ".text")
					{
						state = DECLARATION;
						it++;
					}
					else if (it->type() == ERROR)
					{
						state = ERR;
						j = std::to_string(it->line());
						error.set("Error:" + j + ":" + " Invalid int value");
						return std::pair<ParseError, VirtualMachine>(error, vm);
						break;

					}
					else if (it->type() != EOL)
					{
						state = ERR;
						j = std::to_string(it->line());
						error.set("Error:" + j + ":" + " Invalid int value");
						return std::pair<ParseError, VirtualMachine>(error, vm);
						break;
					}
					break;
				case DATA:

					if (it->value() == "li")
					{

						temp = it->value();
						it++;
						if (!is_register(it))
						{
							state = ERR;
							j = std::to_string(it->line());
							error.set("Error:" + j + ":" + " Invalid int value");
							return std::pair<ParseError, VirtualMachine>(error, vm);
							break;
						}
						args.push_back(it->value());
						it++;
						if (it->type() != SEP)
						{
							state = ERR;
							j = std::to_string(it->line());
							error.set("Error:" + j + ":" + " Invalid int value");
							return std::pair<ParseError, VirtualMachine>(error, vm);
							break;
						}
						it++;
						if (!is_immediate(it->value()) && !is_string_in_vector(it->value(), var))
						{
							state = ERR;
							j = std::to_string(it->line());
							error.set("Error:" + j + ":" + " Invalid int value");
							return std::pair<ParseError, VirtualMachine>(error, vm);
							break;
						}
						args.push_back(it->value());
						vm.addInstruction(temp, args);
						temp.clear();
						args.clear();
						instructionIndex++;
						it++;
						if (it->type() != EOL)
						{
							state = ERR;
							j = std::to_string(it->line());
							error.set("Error:" + j + ":" + " Invalid int value");
							return std::pair<ParseError, VirtualMachine>(error, vm);
							break;
						}
						else if (it->type() == ERROR)
						{
							state = ERR;
							j = std::to_string(it->line());
							error.set("Error:" + j + ":" + " Invalid int value");
							return std::pair<ParseError, VirtualMachine>(error, vm);
							break;

						}
						else if (it != tokens.end() && it->type() == EOL && it != tokens.end())
						{
							state = CHOICE;
							it++;

							break;
						}
						else if (std::next(it)->type() == EOL)
						{
							it++;
							it++;
							state = CHOICE;
						}
						else if (it->type() != EOL)
						{
							state = ERR;
							break;
						}
						break;
					}
					else
					{
						temp = it->value();
						it++;
						if (!is_register(it))
						{
							state = ERR;
							j = std::to_string(it->line());
							error.set("Error:" + j + ":" + " Invalid Register");
							return std::pair<ParseError, VirtualMachine>(error, vm);
							break;
						}
						args.push_back(it->value());
						it++;
						if (it->type() != SEP)
						{
							state = ERR;
							j = std::to_string(it->line());
							error.set("Error:" + j + ":" + " Invalid SEP");
							return std::pair<ParseError, VirtualMachine>(error, vm);
							break;
						}
						it++;
						if (is_register(it) || is_string_in_vector(it->value(), labels) || (is_immediate(it->value()) && std::next(it)->type() != OPEN_PAREN))

						{
							args.push_back(it->value());
							vm.addInstruction(temp, args);
							instructionIndex++;
							temp.clear();
							args.clear();
							it++;
						}
						else if (isDigit(it->value()) && it->type() == STRING && std::next(it)->type() == OPEN_PAREN)
						{
							args.push_back(it->value());
							it++;
							if (it->type() != OPEN_PAREN)
							{
								state = ERR;
								j = std::to_string(it->line());
								error.set("Error:" + j + ":" + " Invalid memref");
								return std::pair<ParseError, VirtualMachine>(error, vm);
								break;
							}
							it++;
							if (!is_register(it) && !is_string_in_vector(it->value(), labels) && !is_immediate(it->value()))
							{
								state = ERR;
								j = std::to_string(it->line());
								error.set("Error:" + j + ":" + " Invalid memref");
								return std::pair<ParseError, VirtualMachine>(error, vm);
								break;
							}
							args.push_back(it->value());
							it++;
							if (it->type() != CLOSE_PAREN)
							{
								state = ERR;
								j = std::to_string(it->line());
								error.set("Error:" + j + ":" + " Invalid memref");
								return std::pair<ParseError, VirtualMachine>(error, vm);
								break;
							}
							vm.addInstruction(temp, args);
							temp.clear();
							args.clear();
							instructionIndex++;
							it++;
						}
						else
						{
							if (it->type() != OPEN_PAREN)
							{
								state = ERR;
								j = std::to_string(it->line());
								error.set("Error:" + j + ":" + " Invalid memref");
								return std::pair<ParseError, VirtualMachine>(error, vm);
								break;
							}
							it++;
							if (!is_register(it) && !is_string_in_vector(it->value(), labels) && !is_immediate(it->value()))
							{
								state = ERR;
								j = std::to_string(it->line());
								error.set("Error:" + j + ":" + " Invalid memref");
								return std::pair<ParseError, VirtualMachine>(error, vm);
								break;
							}
							args.push_back(it->value());
							it++;
							if (it->type() != CLOSE_PAREN)
							{
								state = ERR;
								j = std::to_string(it->line());
								error.set("Error:" + j + ":" + " Invalid memref");
								return std::pair<ParseError, VirtualMachine>(error, vm);
								break;
							}
							vm.addInstruction(temp, args);
							temp.clear();
							args.clear();
							instructionIndex++;
							it++;
						}
						if (it->type() == ERROR)
						{
							state = ERR;
							j = std::to_string(it->line());
							error.set("Error:" + j + ":" + " Invalid memref");
							return std::pair<ParseError, VirtualMachine>(error, vm);
							break;
						}
						if (it != tokens.end() && it->type() == EOL && it != tokens.end())
						{
							state = CHOICE;
							it++;
							break;
						}
						else if (std::next(it)->type() == EOL)
						{
							it++;
							it++;
						}
						else if (it->type() != EOL)
						{
							state = ERR;
							break;

						}
						if (state == ERR)
						{
							break;
						}

					}
					break;
				case ARITWO:

					temp = it->value();
					it++;
					if (!is_register(it))
					{
						state = ERR;
						j = std::to_string(it->line());
						error.set("Error:" + j + ":" + " Invalid instruction");
						return std::pair<ParseError, VirtualMachine>(error, vm);
						break;
					}
					args.push_back(it->value());
					it++;
					if (it->type() != SEP)
					{
						state = ERR;
						j = std::to_string(it->line());
						error.set("Error:" + j + ":" + " Invalid instruction");
						return std::pair<ParseError, VirtualMachine>(error, vm);
						break;
					}
					it++;
					if (!is_register(it))
					{
						state = ERR;
						j = std::to_string(it->line());
						error.set("Error:" + j + ":" + " Invalid instruction");
						return std::pair<ParseError, VirtualMachine>(error, vm);
						break;
					}
					args.push_back(it->value());
					it++;
					if (it->type() == SEP)
					{
						state = DIV;
						it++;
						break;
					}
					if (it->type() != EOL)
					{
						state = ERR;
						j = std::to_string(it->line());
						error.set("Error:" + j + ":" + " Invalid instruction");
						return std::pair<ParseError, VirtualMachine>(error, vm);
						break;
					}
					vm.addInstruction(temp, args);
					temp.clear();
					args.clear();
					instructionIndex++;
					if (it != tokens.end() && it->type() == EOL && it != tokens.end())
					{
						state = CHOICE;
						it++;
						break;
					}
					else if (std::next(it)->type() == EOL)
					{
						it++;
						it++;
					}
					else if (it->type() != EOL)
					{
						state = ERR;
						break;

					}
					break;
				case DIV:
					if (it->type() != STRING)
					{
						state = ERR;
						j = std::to_string(it->line());
						error.set("Error:" + j + ":" + " Invalid register");
						return std::pair<ParseError, VirtualMachine>(error, vm);
						break;


					}
					if (!is_register(it) && !isDigit(it->value()) && !is_string_in_vector(it->value(),var))
					{
						state = ERR;
						j = std::to_string(it->line());
						error.set("Error:" + j + ":" + " Invalid register");
						return std::pair<ParseError, VirtualMachine>(error, vm);
						break;
					}
					args.push_back(it->value());
					vm.addInstruction(temp, args);
					temp.clear();
					args.clear();
					instructionIndex++;
					it++;
					if (it->type() != EOL)
					{
						state = ERR;
						j = std::to_string(it->line());
						error.set("Error:" + j + ":" + " Invalid instructions");
						return std::pair<ParseError, VirtualMachine>(error, vm);
						break;
					}
					if (it->type() == ERROR)
					{
						state = ERR;
						j = std::to_string(it->line());
						error.set("Error:" + j + ":" + " Invalid register");
						return std::pair<ParseError, VirtualMachine>(error, vm);
						break;
					}
					if (it != tokens.end() && it->type() == EOL && it != tokens.end())
					{
						state = CHOICE;
						it++;
						break;
					}

					break;
				case ARITHREE:
					temp = it->value();
					it++;
					if (!is_register(it))
					{
						state = ERR;
						j = std::to_string(it->line());
						error.set("Error:" + j + ":" + " Invalid instruction");
						return std::pair<ParseError, VirtualMachine>(error, vm);
						break;
					}
					args.push_back(it->value());
					it++;
					if (it->type() != SEP)
					{
						state = ERR;
						j = std::to_string(it->line());
						error.set("Error:" + j + ":" + " Invalid instruction");
						return std::pair<ParseError, VirtualMachine>(error, vm);
						break;
					}
					it++;
					if (!is_register(it))
					{
						state = ERR;
						j = std::to_string(it->line());
						error.set("Error:" + j + ":" + " Invalid instruction");
						return std::pair<ParseError, VirtualMachine>(error, vm);
						break;
					}
					args.push_back(it->value());
					it++;
					if (it->type() != SEP)
					{
						state = ERR;
						j = std::to_string(it->line());
						error.set("Error:" + j + ":" + " Invalid instruction");
						return std::pair<ParseError, VirtualMachine>(error, vm);
						break;
					}
					it++;
					if (!is_register(it) && !is_immediate(it->value()) && !is_string_in_vector(it->value(), var))
					{
						state = ERR;
						j = std::to_string(it->line());
						error.set("Error:" + j + ":" + " Invalid instruction");
						return std::pair<ParseError, VirtualMachine>(error, vm);
						break;
					}
					args.push_back(it->value());
					it++;
					vm.addInstruction(temp, args);
					instructionIndex++;
					temp.clear();
					args.clear();
					if (it->type() != EOL)
					{
						state = ERR;
						j = std::to_string(it->line());
						error.set("Error:" + j + ":" + " Invalid instruction");
						return std::pair<ParseError, VirtualMachine>(error, vm);
						break;
					}
					if (it->type() == ERROR)
					{
						state = ERR;
						j = std::to_string(it->line());
						error.set("Error:" + j + ":" + " Invalid memref");
						return std::pair<ParseError, VirtualMachine>(error, vm);;
						break;
					}
					if (it != tokens.end() && it->type() == EOL && it != tokens.end())
					{
						state = CHOICE;
						it++;
						break;
					}
					else if (std::next(it)->type() == EOL)
					{
						it++;
						it++;
					}
					else if (it->type() != EOL)
					{
						state = ERR;
						break;

					}




					break;
				case LOGICAL:
					if (it->value() == "not")
					{
						temp = it->value();
						it++;
						if (!is_register(it))
						{
							state = ERR;
							j = std::to_string(it->line());
							error.set("Error:" + j + ":" + " Invalid memref");
							return std::pair<ParseError, VirtualMachine>(error, vm);
							break;
						}
						args.push_back(it->value());
						it++;
						if (it->type() != SEP)
						{
							state = ERR;
							j = std::to_string(it->line());
							error.set("Error:" + j + ":" + " Invalid instruction");
							return std::pair<ParseError, VirtualMachine>(error, vm);
							break;
						}
						it++;
						if (!is_register(it) && !isDigit(it->value()) && !is_string_in_vector(it->value(),var))
						{
							state = ERR;
							j = std::to_string(it->line());
							error.set("Error:" + j + ":" + " Invalid memref");
							return std::pair<ParseError, VirtualMachine>(error, vm);
							break;
						}
						args.push_back(it->value());
						vm.addInstruction(temp, args);
						instructionIndex++;
						temp.clear();
						args.clear();
						it++;
						if (it->type() != EOL)
						{
							state = ERR;
							j = std::to_string(it->line());
							error.set("Error:" + j + ":" + " Invalid instruction");
							return std::pair<ParseError, VirtualMachine>(error, vm);
							break;
						}
						if (it != tokens.end() && it->type() == EOL && it != tokens.end())
						{
							state = CHOICE;
							it++;
							break;
						}
					}
					else
					{
						temp = it->value();
						it++;
						if (!is_register(it))
						{
							state = ERR;
							j = std::to_string(it->line());
							error.set("Error:" + j + ":" + " Invalid instruction");
							return std::pair<ParseError, VirtualMachine>(error, vm);
							break;
						}
						args.push_back(it->value());
						it++;
						if (it->type() != SEP)
						{
							state = ERR;
							j = std::to_string(it->line());
							error.set("Error:" + j + ":" + " Invalid instruction");
							return std::pair<ParseError, VirtualMachine>(error, vm);
							break;
						}
						it++;
						if (!is_register(it))
						{
							state = ERR;
							j = std::to_string(it->line());
							error.set("Error:" + j + ":" + " Invalid instruction");
							return std::pair<ParseError, VirtualMachine>(error, vm);
							break;
						}
						args.push_back(it->value());
						it++;
						if (it->type() != SEP)
						{
							state = ERR;
							j = std::to_string(it->line());
							error.set("Error:" + j + ":" + " Invalid instruction");
							return std::pair<ParseError, VirtualMachine>(error, vm);;
							break;
						}
						it++;
						if (!is_register(it) && !isDigit(it->value()) && !is_string_in_vector(it->value(), var))
						{
							state = ERR;
							j = std::to_string(it->line());
							error.set("Error:" + j + ":" + " Invalid instruction");
							return std::pair<ParseError, VirtualMachine>(error, vm);
							break;
						}
						args.push_back(it->value());
						vm.addInstruction(temp, args);
						instructionIndex++;
						temp.clear();
						args.clear();
						it++;
						if (it->type() != EOL)
						{
							state = ERR;
							j = std::to_string(it->line());
							error.set("Error:" + j + ":" + " Invalid instruction");
							return std::pair<ParseError, VirtualMachine>(error, vm);
							break;
						}

					}
					if (it != tokens.end() && it->type() == EOL && it != tokens.end())
					{
						state = CHOICE;
						it++;
						break;
					}
					else if (std::next(it)->type() == EOL)
					{
						it++;
						it++;
					}
					else if (it->type() != EOL)
					{
						state = ERR;
						break;

					}

					break;

				case CONTROL:
					if (it->value() == "j")
					{
						temp = it->value();
						it++;
						if (!is_label2(it))
						{
							state = ERR;
							j = std::to_string(it->line());
							error.set("Error:" + j + ":" + " Invalid instruction");
							return std::pair<ParseError, VirtualMachine>(error, vm);
							break;
						}
						args.push_back(it->value());
						vm.addInstruction(temp, args);
						instructionIndex++;
						temp.clear();
						args.clear();
						it++;
						if (it->type() != EOL)
						{
							state = ERR;
							j = std::to_string(it->line());
							error.set("Error:" + j + ":" + " Invalid instruction");
							return std::pair<ParseError, VirtualMachine>(error, vm);
							break;

						}
						if (it != tokens.end() && it->type() == EOL && it != tokens.end())
						{
							state = CHOICE;
							it++;
							break;
						}
					}
					else
					{
						temp = it->value();
						it++;
						if (!is_register(it))
						{
							state = ERR;
							j = std::to_string(it->line());
							error.set("Error:" + j + ":" + " Invalid instruction");
							return std::pair<ParseError, VirtualMachine>(error, vm);
							break;
						}
						args.push_back(it->value());
						it++;
						if (it->type() != SEP)
						{
							state = ERR;
							j = std::to_string(it->line());
							error.set("Error:" + j + ":" + " Invalid instruction");
							return std::pair<ParseError, VirtualMachine>(error, vm);
							break;
						}
						it++;
						if (!is_register(it) && !isDigit(it->value()))
						{
							state = ERR;
							j = std::to_string(it->line());
							error.set("Error:" + j + ":" + " Invalid instruction");
							return std::pair<ParseError, VirtualMachine>(error, vm);
							break;
						}
						args.push_back(it->value());
						it++;
						if (it->type() != SEP)
						{
							state = ERR;
							j = std::to_string(it->line());
							error.set("Error:" + j + ":" + " Invalid instruction");
							return std::pair<ParseError, VirtualMachine>(error, vm);;
							break;
						}
						it++;
						if (!is_label2(it))
						{
							state = ERR;
							j = std::to_string(it->line());
							error.set("Error:" + j + ":" + " Invalid instruction");
							return std::pair<ParseError, VirtualMachine>(error, vm);
							break;
						}
						args.push_back(it->value());
						vm.addInstruction(temp, args);
						instructionIndex++;
						temp.clear();
						args.clear();
						it++;
						if (it->type() != EOL)
						{
							state = ERR;
							j = std::to_string(it->line());
							error.set("Error:" + j + ":" + " Invalid instruction");
							return std::pair<ParseError, VirtualMachine>(error, vm);
							break;
						}
						if (it != tokens.end() && it->type() == EOL && it != tokens.end())
						{
							state = CHOICE;
							it++;
							break;
						}
						else if (std::next(it)->type() == EOL)
						{
							it++;
							it++;
						}
						else if (it->type() != EOL)
						{
							state = ERR;
							break;

						}
					}

					break;
				case MOVE:
					if (it->value() == "move")
					{
						temp = it->value();
						it++;
						if (!is_register(it))
						{
							state = ERR;
							j = std::to_string(it->line());
							error.set("Error:" + j + ":" + " Invalid instruction");
							return std::pair<ParseError, VirtualMachine>(error, vm);
							break;
						}
						args.push_back(it->value());
						it++;
						if (it->type() != SEP)
						{
							state = ERR;
							j = std::to_string(it->line());
							error.set("Error:" + j + ":" + " Invalid instruction");
							return std::pair<ParseError, VirtualMachine>(error, vm);
							break;
						}
						it++;
						if (!is_register(it))
						{
							state = ERR;
							j = std::to_string(it->line());
							error.set("Error:" + j + ":" + " Invalid instruction");
							return std::pair<ParseError, VirtualMachine>(error, vm);
							break;
						}
						args.push_back(it->value());
						vm.addInstruction(temp, args);
						instructionIndex++;
						temp.clear();
						args.clear();
						it++;
						if (it->type() != EOL)
						{
							state = ERR;
							j = std::to_string(it->line());
							error.set("Error:" + j + ":" + " Invalid instruction");
							return std::pair<ParseError, VirtualMachine>(error, vm);;
							break;
						}
						if (it != tokens.end() && it->type() == EOL && it != tokens.end())
						{
							state = CHOICE;
							it++;
							break;
						}

					}
					else
					{
						temp = it->value();
						it++;
						if (!is_register(it))
						{
							state = ERR;
							j = std::to_string(it->line());
							error.set("Error:" + j + ":" + " Invalid instruction");
							return std::pair<ParseError, VirtualMachine>(error, vm);
							break;
						}
						args.push_back(it->value());
						vm.addInstruction(temp, args);
						instructionIndex++;
						args.clear();
						temp.clear();
						it++;
						if (it->type() != EOL)
						{
							state = ERR;
							j = std::to_string(it->line());
							error.set("Error:" + j + ":" + " Invalid instruction");
							return std::pair<ParseError, VirtualMachine>(error, vm);
							break;
						}
					}
					if (it != tokens.end() && it->type() == EOL && it != tokens.end())
					{
						state = CHOICE;
						it++;
						break;
					}
					else if (std::next(it)->type() == EOL)
					{
						it++;
						it++;
					}
					else if (it->type() != EOL)
					{
						state = ERR;
						break;

					}
					break;
				case NOP:
					temp = it->value();
					it++;
					if (it->type() != EOL)
					{
						j = std::to_string(it->line());
						error.set("Error:" + j + ":" + " Invalid instruction");
						//return error;
						return std::pair<ParseError, VirtualMachine>(error, vm);
						break;
					}
					vm.addInstruction(temp, args);
					instructionIndex++;
					if (it != tokens.end() && it->type() == EOL && it != tokens.end())
					{
						state = CHOICE;
						it++;
						break;
					}
					break;
				case ERR:

					j = std::to_string(it->line());
					error.set("Error:" + j + ":" + " Invalid instruction");
					//return error;
					return std::pair<ParseError, VirtualMachine>(error, vm);
					break;


				case HALT:
					//return error;
					return std::pair<ParseError, VirtualMachine>(error, vm);
					break;

				};

			} while ((state != ERR) && (state != HALT));
		}
		else
		{
			error.set("Error:2: No lines to parse");
			return std::pair<ParseError, VirtualMachine>(error, vm);
		}
		return std::pair<ParseError, VirtualMachine>(error, vm);
		//return error;
	}

} // namespace si