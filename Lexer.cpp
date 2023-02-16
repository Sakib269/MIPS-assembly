#include <istream>
#include <string>
#include <cctype>
#include "Lexer.hpp"
#include "Token.hpp"

namespace simmips
{

	TokenList tokenize(std::istream& input)
	{
		TokenList list;
		bool opening = false;
		bool closing = false;
		bool delimopen = false;
		int open = 0;
		int close = 0;
		int k = 0;
		int j = 0;
		int z = 0;

		// Keep track of the line number
		size_t line_number = 1;

		// Read lines from the input stream until the end of file is reached
		std::string line;
		while (std::getline(input, line))
		{
			simmips::TokenType type = simmips::TokenType::STRING;
			if (line.empty() || line[0] == '#')
			{
				continue;
			}
			for (std::size_t i = 0; i < line.size(); ++i)
			{
				if (line[i] == '#')
				{
					break;
				}
				
				else if (line[i] == '(' && opening == false)
				{
					open++;
					closing = false;
					opening = true;
					if (i == 0)
					{
						list.push_back(simmips::Token(type, line_number, line.substr(0, 1)));
						continue;
					}
					list.push_back(simmips::Token(simmips::TokenType::STRING, line_number, line.substr(0, i)));
					list.push_back(simmips::Token(simmips::TokenType::OPEN_PAREN, line_number, line.substr(i, i)));
					k = i + 1;
				}
				else if (line[i] == '(' && opening == true)
				{
					list.push_back(simmips::Token(simmips::TokenType::ERROR, line_number, "Error: Did not close paren."));
					return list;
					break;
				}

				else if (line[i] == ')' && closing == false && opening == true)
				{
					opening = false;
					closing = true;
					list.push_back(simmips::Token(simmips::TokenType::STRING, line_number, line.substr(k, i - k)));
					list.push_back(simmips::Token(simmips::TokenType::CLOSE_PAREN, line_number, line.substr(i, i)));
					close++;
				}
				else if (line[i] == '(' && open != close)
				{
					list.push_back(simmips::Token(simmips::TokenType::ERROR, line_number, "Error: Did not close paren."));
					return list;
					break;
				}
				else if (line[i] == ')' && closing == true && opening == false)
				{
					list.push_back(simmips::Token(simmips::TokenType::ERROR, line_number, "Error: Did not close paren."));
					return list;
					break;
				}
				else if (line[i] == '"' && delimopen == true)
				{
					delimopen = false;
					list.push_back(simmips::Token(simmips::TokenType::STRING, line_number, line.substr(z, i - z)));
					list.push_back(simmips::Token(simmips::TokenType::STRING_DELIM, line_number, line.substr(i, i)));
				}
				else if (line[i] == '"' && delimopen == false)
				{
					if (i == line.size() - 1)
					{
						continue;
					}
					delimopen = true;
					list.push_back(simmips::Token(simmips::TokenType::STRING_DELIM, line_number,"\""));
					z = i + 1;

				}
				else if (line[i] == '=')
				{
					type = simmips::TokenType::EQUAL;
					list.push_back(simmips::Token(type, line_number, line.substr(i, 1)));
				}
				else if (line[i] == ',')
				{
					type = simmips::TokenType::SEP;
					list.push_back(simmips::Token(type, line_number, line.substr(i, i)));


				}
				else if (line[i] == ' ' && delimopen == false)
				{
					if (type == EQUAL)
					{
						type = STRING;
						j = i;
						continue;
					}
					type = simmips::TokenType::STRING;
					if (line.substr(i, i - j) == " =")
					{
						j = i;
						continue;

					}
					if (line.size() <= 1)
					{
						continue;
					}
					list.push_back(simmips::Token(type, line_number, line.substr(j, i - j)));
					j = i;
				}
				else if (line[i] == '\n')
				{
					type = simmips::TokenType::EOL;
					list.push_back(simmips::Token(type, line_number, line.substr(i, i)));
				}
				else if (line[i] == '=')
				{
					type = simmips::TokenType::EQUAL;
					list.push_back(simmips::Token(type, line_number, line.substr(i, i)));

				}
				else if (line[i] == ',')
				{
					type = simmips::TokenType::SEP;
					list.push_back(simmips::Token(type, line_number, ","));
				}
				else if (i == line.size() - 1)
				{
					if (line[line.size() - 1] == '"')
					{
						continue;
					}
					if (line[line.size() - 1] == ')')
					{
						continue;
					}
					if (delimopen == true)
					{
						list.push_back(simmips::Token(simmips::TokenType::ERROR, line_number, "Error: Strings cannot span lines."));
						return list;
						break;
					}

					list.push_back(simmips::Token(type, line_number, line.substr(j, i - j + 1)));

				}

			}
			if (delimopen == true)
			{
				list.push_back(simmips::Token(simmips::TokenType::ERROR, line_number, "Error: Strings cannot span lines."));
				return list;
				break;
			}
			if (type == ERROR) 
			{
				break;
			}
			//list.push_back(simmips::Token(simmips::TokenType::EOL, line_number));
			line_number++;


		}
		return list;
	}
}