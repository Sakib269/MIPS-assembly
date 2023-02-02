
#include <iostream>	
#include <ostream>
#include <utility>
#include <iostream>	
#include <list>
#include "Token.hpp"
using namespace simmips;

simmips::Token::Token(TokenType type, std::size_t line) 
{
	Type = type;
	number = line;
}
simmips::Token::Token(TokenType type, std::size_t line, const std::string& value) 
{
	Type = type;
	Value = value;
	number = line;
}
simmips::TokenType simmips::Token::type() const
{
	return Type;
}
size_t simmips::Token::line() const 
{
	return number;
}
const std::string& simmips::Token::value() const 
{
	return Value;
}

std::ostream& simmips::operator<<(std::ostream& oss, simmips::TokenType t)
{
	std::string chudi[] = {"EOL", "SEP", "OPEN_PAREN", "CLOSE_PAREN", "STRING_DELIM", "EQUAL","STRING", "ERROR"};
	oss << chudi[t];
	return oss;
}

std::ostream& simmips::operator<<(std::ostream& oss, const simmips::Token& t)
{
	std::string chudi[] = { "EOL", "SEP", "OPEN_PAREN", "CLOSE_PAREN", "STRING_DELIM", "EQUAL","STRING", "ERROR"};
	oss << "Token: type(" << chudi[t.type()] << ")" << " value (" << t.value() << ")" << " source line (" << t.line() << ")";
	return oss;
}
bool simmips::operator==(const simmips::Token& t1, const simmips::Token& t2) 
{
	std::string chudi[] = { "EOL", "SEP", "OPEN_PAREN", "CLOSE_PAREN", "STRING_DELIM", "EQUAL","STRING", "ERROR" };
	if (chudi[t1.type()] != chudi[t2.type()] || t1.line() != t2.line() || t1.value() != t2.value())
	{
		return false;
	}
	return true;
}
bool simmips::operator!=(const simmips::Token& t1, const simmips::Token& t2)
{
	std::string chudi[] = { "EOL", "SEP", "OPEN_PAREN", "CLOSE_PAREN", "STRING_DELIM", "EQUAL","STRING", "ERROR" };
	/*if (chudi[t1.type()] == chudi[t2.type()] || t1.line() == t2.line() || t1.value() == t2.value())
	{
		return false;
	}*/
	if (t1 == t2) 
	{
		return false;
	}
	return true;
}