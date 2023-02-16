#include "Parser.hpp"
#include <string>
#include <iostream>


namespace simmips
{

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

	ParseError parse(const TokenList& tokens)
	{
		TokenList::const_iterator it = tokens.begin();
		TokenList::const_iterator end = tokens.end();
		it->value();
		end->type();
		return ParseError();
	}

} // namespace si