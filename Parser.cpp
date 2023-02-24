#include "Parser.hpp"
#include <string>
#include <iostream>
#include <algorithm>
#include <cwctype>


namespace simmips
{
	enum StateType { DECLARATION, CONSTANT, LABEL, LAYOUT, INT_LAYOUT, STRING_LAYOUT, INTEGER, HALT, ERR };
	enum class InputValue { OPEN, CLOSE, OPERATOR, NUMBER, EOT, END };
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
	InputValue classify(TokenList::const_iterator it, TokenList::const_iterator end) {

		InputValue input = InputValue::EOT;

		if (it == end) {
			input = InputValue::EOT;
		}
		else if (it->type() == simmips::TokenType::OPEN_PAREN) {
			input = InputValue::OPEN;
		}
		else if (it->type() == simmips::TokenType::CLOSE_PAREN) {
			input = InputValue::CLOSE;
		}
		else if (it->type() == TokenType::STRING)
		{
			if (isOp(it->value())) {
				input = InputValue::OPERATOR;
			}
		}
		else if ((it->type() == TokenType::STRING) && isNumber(it->value()))
		{
			input = InputValue::NUMBER;
		}
		else if ((it->type() == TokenType::EOL))
		{
			input = InputValue::END;
		}


		return input;
	}
	bool isAlphaNumeric(const std::string& str)
	{
		auto it = std::find_if(str.begin(), str.end(), [](char const& c) {
			return !isalnum(c);
			});

		return it == str.end();
	}


	ParseError parse(const TokenList& tokens)
	{
		InputValue input = InputValue::END;
		ParseError error;
		if (tokens.empty()) {
			error.set("No tokens to parse.");
			return error;
		}
		if (tokens.front().value() == ".data")
		{
			StateType state = DECLARATION;
			auto it = tokens.begin();
			do
			{

				InputValue input = classify(it, tokens.end());
				++it;
				if (input == InputValue::EOT)
				{
					state = HALT;
				}
				switch (state)
					
				{
				case DECLARATION:
					if (it->value() == ".data")
					{
						it++;
					}
					if (it->value().back() == ':')
					{
						it++;
						if (it->type() == EOL)
						{
							it--;
							state = LABEL;
							break;
						}
						if (it->value() == ".word" || ".half" || ".byte" || ".space" || ".ascii" || ".asciiz")
						{
							it--;
							state = LAYOUT;
							break;
						}

					}
					if (isAlphaNumeric(it->value()))
					{
						state = CONSTANT;
						break;
					}
					else
					{
						state = HALT;
					}

				case CONSTANT:
					if (!isalpha(it->value().front()) && !isAlphaNumeric(it->value()))
					{
						state = ERR;
						error.set("Error: ");
						return error;
						break;
					}
					if (isalpha(it->value().front()) && isAlphaNumeric(it->value()))
					{
						it++;
						if (it->type() != EQUAL)
						{
							state = ERR;
						}
						if (it->type() == EQUAL)
						{
							it++;
							if (!isNumber(it->value()))
							{
								state = ERR;
								error.set("Error in constant.");
								return error;
								break;
							}
							if (isNumber(it->value()))
							{
								it++;
								if (it->type() == EOL)
								{
									state = DECLARATION;
									break;
								}
								if (it->type() != EOL)
								{
									error.set("Error in constant.");
									return error;
									state = ERR;
									break;
								}
							}
						}
					}
				case LABEL:
					if (!isalpha(it->value().front()) && !isAlphaNumeric(it->value()))
					{
						state = ERR;
						error.set("Error: ");
						return error;
						break;
					}
					if (isalpha(it->value().front()) && isAlphaNumeric(it->value()))
					{
						if (it->type() == EOL)
						{

							state = DECLARATION;
							break;
						}
						if (it->type() != EOL)
						{
							state = LAYOUT;
							break;
						}
					}
				case LAYOUT:

					state = HALT;

				};

			} while ((state != ERR) && (state != HALT));
			if (state == ERR)
			{
				error.set("Error occurred.");
				return error;
			}
		}
		if (tokens.front().value() != ".text")
		{
			error.set("No tokens to parse.");
		}
		return ParseError();
	}

} // namespace si