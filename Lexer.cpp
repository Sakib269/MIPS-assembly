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
		int open = 0;
		int close = 0;
		bool commentmid = false;
		bool comment = false;

		// Keep track of the line number
		size_t line_number = 1;

		// Read lines from the input stream until the end of file is reached
		std::string line;
		while (std::getline(input, line))
		{
			simmips::TokenType type = simmips::TokenType::STRING;
			std::string temp = "";
			if (line.empty() || line[0] == '#')
			{
				//comment = true;
				//line_number++;
				continue;
			}
			if (!line.empty())
			{
				for (std::size_t i = 0; i < line.size(); ++i)
				{
					comment = false;
					if (line[i] == '#')
					{
						commentmid = true;
						comment = true;
						break;
					}
					if (line.empty())
					{
						break;
					}

					if (line[i] == '\t') 
					{

					}

					else if (line[i] == '(' && opening == false)
					{
						open++;
						closing = false;
						opening = true;
						if (!temp.empty())
						{
							list.push_back(simmips::Token(type, line_number, temp));
							temp.clear();
						}
						list.push_back(simmips::Token(simmips::TokenType::OPEN_PAREN, line_number, line.substr(i, 1)));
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
						if (!temp.empty())
						{
							list.push_back(simmips::Token(type, line_number, temp));
							temp.clear();
						}
						list.push_back(simmips::Token(simmips::TokenType::CLOSE_PAREN, line_number, line.substr(i, 1)));
						close++;
					}
					else if (line[i] == ')' && closing == true && opening == false)
					{
						list.push_back(simmips::Token(simmips::TokenType::ERROR, line_number, "Error: Did not close paren."));
						return list;
						break;
					}
					else if (line[i] == ')' && closing == false && opening == false)
					{
						list.push_back(simmips::Token(simmips::TokenType::ERROR, line_number, "Error: Did not close paren."));
						return list;
						break;
					}
					else if (line[i] == '"')
					{
						list.push_back(simmips::Token(simmips::TokenType::STRING_DELIM, line_number, "\""));
						std::string literal;

						++i; // skip the opening delimiter
						while (i < line.size() && line[i] != '"')
						{
							literal += line[i];
							++i;
							if (i == line.size())
							{
								list.push_back(simmips::Token(simmips::TokenType::ERROR, line_number, "Missing ending delimiter for string literal"));
								break;

							}

						}

						list.push_back(simmips::Token(simmips::TokenType::STRING, line_number, literal));
						list.push_back(simmips::Token(simmips::TokenType::STRING_DELIM, line_number, "\""));
					}
					else if (line[i] == '=')
					{
						if (!temp.empty())
						{
							list.push_back(simmips::Token(type, line_number, temp));
							temp.clear();
						}
						type = simmips::TokenType::EQUAL;
						list.push_back(simmips::Token(type, line_number, line.substr(i, 1)));
					}
					else if (line[i] == ',')
					{
						if (!temp.empty())
						{
							list.push_back(simmips::Token(type, line_number, temp));
							temp.clear();
						}
						type = simmips::TokenType::SEP;
						list.push_back(simmips::Token(type, line_number, ","));


					}
					else if (line[i] == ' ')
					{
						type = STRING;
						if (!temp.empty())
						{
							list.push_back(simmips::Token(type, line_number, temp));
							temp.clear();
						}


					}


					else if (line[i] == '=')
					{
						type = simmips::TokenType::EQUAL;
						list.push_back(simmips::Token(type, line_number, line.substr(i, i)));

					}
					else if (line[i] == ',')
					{
						if (!temp.empty())
						{
							list.push_back(simmips::Token(STRING, line_number, temp));
							temp.clear();
						}
						list.push_back(simmips::Token(SEP, line_number, line.substr(i, i)));
					}
					else if (i == line.size() - 1)
					{
						temp += line[i];
						list.push_back(simmips::Token(simmips::TokenType::STRING, line_number, temp));
					}
					else
					{
						temp += line[i];
					}


				}
			}
			if (open != close)
			{
				list.push_back(simmips::Token(simmips::TokenType::ERROR, line_number, "Parens aint matching."));
				break;
			}
			if (commentmid == true)
			{
				list.push_back(simmips::Token(simmips::TokenType::EOL, line_number));
				commentmid = false;
			}
			if (type != ERROR && !list.empty())
			{
				if (comment == true)
				{
					line_number++;
					continue;

				}
				list.push_back(simmips::Token(simmips::TokenType::EOL, line_number));
				line_number++;
			}




		}
		return list;
	}
}
