#include "Parser.hpp"
#include <string>
#include <iostream>
#include <algorithm>
#include <cwctype>
#include <vector>

namespace simmips
{
	extern std::vector<std::string> var;
	extern std::vector<std::string> val;
	enum StateType { DECLARATION, CHOICE, CONSTANT, LABEL, LAYOUT, HALT, ERR };
	void ParseError::set(const std::string& message)
	{
		// Set the error message.
		error_message = message;
	}

	ParseError::operator bool() const noexcept
	{
		// Return true if an error message is set.
		return !error_message.empty();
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
	bool is_label(const TokenList::const_iterator& it) {

		const Token& token = *it;


		// Check if the token is an identifier
		if (token.type() != simmips::TokenType::STRING)
		{
			return false;
		}

		const std::string& identifier = token.value();
		if (!isalpha(it->value()[0]))
		{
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
	bool inRanges(signed low, signed high, double x)
	{
		return (low <= x && x <= high);
	}

	ParseError parse(const TokenList& tokens)
	{
		ParseError error;
		bool sin = false;
		double k = 0;
		bool cons = false;
		bool found = false;
		std::string j = "";
		std::vector<std::string> var;
		std::vector<std::string> val;
		if (tokens.empty()) {
			error.set("Error:1: No lines to parse");
			return error;
		}
		if (tokens.front().value() == ".data")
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
						return error;
						break;

					}
					if (it->value() == ".data")
					{
						it++;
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
						return error;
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
						return error;
						break;

					}
					if (it->value() == ".data")
					{
						state = DECLARATION;
						break;
					}

					if (is_label(it))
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
					if (is_constant(it, tokens.end(), var, val))
					{
						state = CONSTANT;
						if (it->value() == "")
						{
							state = ERR;
							j = std::to_string(it->line());
							error.set("Error:" + j + ":" + " Invalid int value");
							return error;
							break;
						}
						it++;
						if (it->type() != EOL)
						{
							state = ERR;
							j = std::to_string(it->line());
							error.set("Error:" + j + ":" + " Invalid int value");
							return error;
							break;
						}
						break;
					}
					else if (!is_constant(it, tokens.end(), var, val) && (it->type() != EOL))
					{
						state = ERR;
						j = std::to_string(it->line());
						error.set("Error:" + j + ":" + " Invalid int value");
						return error;
						break;
					}
					else if (!is_label(it) && (it->type() != EOL))
					{
						state = ERR;
						j = std::to_string(it->line());
						error.set("Error:" + j + ":" + " Invalid int value");
						return error;
						break;
					}
					else if (it->type() == EOL)
					{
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
				case CONSTANT:
					if (it->type() == ERROR)
					{
						state = ERR;
						j = std::to_string(it->line());
						error.set("Error:" + j + ":" + " Invalid int value");
						return error;
						break;

					}
					if (it->value() == ".data")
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
							return error;
							break;
						}
						it++;
						if (it->type() != EOL)
						{
							state = ERR;
							j = std::to_string(it->line());
							error.set("Error:" + j + ":" + " Invalid int value");
							return error;
							break;
						}
						break;
					}
					if (is_label(it))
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
						return error;
						break;

					}
					if (it->value() == ".data")
					{
						state = DECLARATION;
						break;
					}
					if (it == tokens.end())
					{
						state = HALT;
						break;
					}
					if (is_label(it))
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
					if (is_constant(it, tokens.end(), var, val))
					{
						state = CONSTANT;
						if (it->value() == "")
						{
							state = ERR;
							j = std::to_string(it->line());
							error.set("Error:" + j + ":" + " Invalid int value");
							return error;
							break;
						}
						it++;
						if (it->type() != EOL)
						{
							state = ERR;
							j = std::to_string(it->line());
							error.set("Error:" + j + ":" + " Invalid int value");
							return error;
							break;
						}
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
						return error;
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
						return error;
						break;

					}
					if (it->value() == ".data")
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
								return error;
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
									return error;
									break;
								}
							}
							else if (it->value() == "" || !std::stod(it->value()) || it->type() != STRING)
							{
								state = ERR;
								j = std::to_string(it->line());
								error.set("Error:" + j + ":" + " Invalid int value");
								return error;
								break;
							}
							if (cons == true && sin == true)
							{
								if (!inRanges(-2147483648, 2147483647, k))
								{
									j = std::to_string(it->line());
									error.set("Error:" + j + ":" + " Invalid int value");
									state = ERR;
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
									break;
								}
							}
							else if (it->value() == "" || !std::stod(it->value()) || it->type() != STRING)
							{
								state = ERR;
								j = std::to_string(it->line());
								error.set("Error:" + j + ":" + " Invalid int value");
								return error;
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
									break;
								}
							}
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
								return error;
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
									return error;
									break;
								}
							}
							else if (it->value() == "" || !std::stod(it->value()) || it->type() != STRING)
							{
								state = ERR;
								j = std::to_string(it->line());
								error.set("Error:" + j + ":" + " Invalid int value");
								return error;
								break;
							}
							if (cons == true && sin == true)
							{
								if (!inRanges(-32768, 32767, k))
								{
									j = std::to_string(it->line());
									error.set("Error:" + j + ":" + " Invalid int value");
									state = ERR;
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
								return error;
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
									break;
								}
							}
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
								return error;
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
									return error;
									break;
								}
							}
							else if (it->value() == "" || !std::stod(it->value()) || it->type() != STRING)
							{
								state = ERR;
								j = std::to_string(it->line());
								error.set("Error:" + j + ":" + " Invalid int value");
								return error;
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
								return error;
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
									break;
								}
							}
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
								return error;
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
									return error;
									break;
								}
							}
							else if (it->value() == "" || !std::stod(it->value()) || it->type() != STRING)
							{
								state = ERR;
								j = std::to_string(it->line());
								error.set("Error:" + j + ":" + " Invalid int value");
								return error;
								break;
							}
							if (k < 0)
							{
								state = ERR;
								j = std::to_string(it->line());
								error.set("Error:" + j + ":" + " Invalid int value");
								return error;
								break;
							}
							if (cons == true && sin == true)
							{
								if (!inRanges(-2147483648, 2147483647, k))
								{
									j = std::to_string(it->line());
									error.set("Error:" + j + ":" + " Invalid int value");
									state = ERR;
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
									break;
								}
							}
							else if (it->value() == "" || !std::stod(it->value()) || it->type() != STRING)
							{
								state = ERR;
								j = std::to_string(it->line());
								error.set("Error:" + j + ":" + " Invalid int value");
								return error;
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
									return error;
									break;
								}
								if (!inRanges(-2147483648, 2147483647, k))
								{
									j = std::to_string(it->line());
									error.set("Error:" + j + ":" + " Invalid int value");
									state = ERR;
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
									return error;
									break;
								}
								if (!inRange(0, 4294967295, k))
								{
									j = std::to_string(it->line());
									error.set("Error:" + j + ":" + " Invalid int value");
									state = ERR;
									break;
								}
							}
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
							break;
						}
						it++;
						if (it->type() != STRING || it->type() == ERROR)
						{
							j = std::to_string(it->line());
							error.set("Error:" + j + ":" + " Invalid int value");
							state = ERR;
							break;
						}
						it++;
						if (it->type() != STRING_DELIM || it->type() == ERROR)
						{
							j = std::to_string(it->line());
							error.set("Error:" + j + ":" + " Invalid int value");
							state = ERR;
							break;
						}
						it++;
						if (it->type() != EOL || it->type() == ERROR)
						{
							j = std::to_string(it->line());
							error.set("Error:" + j + ":" + " Invalid int value");
							state = ERR;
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
							break;
						}
						it++;
						if (it->type() != STRING)
						{
							j = std::to_string(it->line());
							error.set("Error:" + j + ":" + " Invalid int value");
							state = ERR;
							break;
						}
						it++;
						if (it->type() != STRING_DELIM || it->type() == ERROR)
						{
							j = std::to_string(it->line());
							error.set("Error:" + j + ":" + " Invalid int value");
							state = ERR;
							break;
						}
						it++;
						if (it->type() != EOL)
						{
							j = std::to_string(it->line());
							error.set("Error:" + j + ":" + " Invalid int value");
							state = ERR;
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
							break;

						}
					}
					else if (it->type() == ERROR)
					{
						state = ERR;
						j = std::to_string(it->line());
						error.set("Error:" + j + ":" + " Invalid int value");
						state = ERR;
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
				case ERR:


					return error;
					break;


				case HALT:
					return error;
					break;

				};

			} while ((state != ERR) && (state != HALT));
		}
		/*if (tokens.front().value() != ".text" && state != HALT)
		{
			error.set("No tokens to parse.");
		}*/
		return error;
	}


} // namespace si