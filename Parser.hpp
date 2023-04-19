#pragma once
#ifndef _PARSER
#define _PARSER
#include "Token.hpp"
#include <iostream>	
#include <ostream>
#include <utility>
#include <iostream>	
#include <list>
#include "VirtualMachine.hpp"
#include "VirtualMachineInterface.hpp"
#include <vector>

namespace simmips
{
	

	/// Class to hold the error code from parsing.
	///
	/// If operator bool() returns true, an error occurred during parsing
	/// and message() returns a description of the error.
	class ParseError 
	{
	public:
		/// set parse error with optional constant message
		void set(const std::string& message);

		/// convert to bool returns true if error is set, else false
		operator bool() const noexcept;

		/// returns string that contains the error message if set
		/// returns empty string otherwise
		std::string message();
		
		
	private:
		std::string error_message;
		std::vector<std::string> val;
		std::vector<std::string> var;
	};

	std::pair<ParseError, VirtualMachine> parseVM(const TokenList& tokens);
	ParseError parse(const TokenList& tokens);
	//ParseError is_constant(TokenList::const_iterator& it, const TokenList::const_iterator& end);
	
}
#endif