#include "Lexer.hpp"
#include "catch.hpp"
#include "Token.hpp"
#include <sstream>
#include <ostream>
using namespace simmips;
//TEST_CASE("Tokenize string one per line", "[lexer]")
//{
//    std::istringstream input("This \n is \n a\n string");
//    simmips::TokenList tokens = simmips::tokenize(input);
//
//    REQUIRE(tokens.size() == 4);
//    // REQUIRE(tokens.front().type() == simmips::TokenType::STRING);
//    //REQUIRE(tokens.front().value() == "\"");
//}
TEST_CASE("Tokenize string delimiter", "[lexer]")
{
    std::istringstream input("This is a string \n");
    simmips::TokenList tokens = simmips::tokenize(input);

    REQUIRE(tokens.size() == 4);
   // REQUIRE(tokens.front().type() == simmips::TokenType::STRING);
   //REQUIRE(tokens.front().value() == "\"");
}
TEST_CASE("Tokenize open parenthesis", "[lexer]")
{
    std::istringstream input("1(t1)");
    simmips::TokenList tokens = simmips::tokenize(input);
    REQUIRE(tokens.size() == 4);
    REQUIRE(tokens.back().type() == simmips::TokenType::CLOSE_PAREN);
    
}
TEST_CASE("Tokenize error parenthesis", "[lexer]")
{
    std::istringstream input("((");
    simmips::TokenList tokens = simmips::tokenize(input);
    REQUIRE(tokens.size() == 2);
    REQUIRE(tokens.back().type() == simmips::TokenType::ERROR);

}
TEST_CASE("Tokenize equal sign", "[lexer]")
{
    std::istringstream input("Length = 10");
    simmips::TokenList tokens = simmips::tokenize(input);
    REQUIRE(tokens.size() == 3);
    REQUIRE(tokens.back().type() == simmips::TokenType::STRING);
    REQUIRE(tokens.front().type() == simmips::TokenType::STRING);
    REQUIRE(tokens.back().value() == " 10");
}
TEST_CASE("Tokenize end of line", "[lexer]")
{
    std::istringstream input("");
    simmips::TokenList tokens = simmips::tokenize(input);
    REQUIRE(tokens.size() == 0);
    //REQUIRE(tokens.front().type() == simmips::TokenType::STRING);
}
TEST_CASE("Tokenize comments", "[lexer]")
{
    std::istringstream input("# Should not work ");
    simmips::TokenList tokens = simmips::tokenize(input);
    REQUIRE(tokens.size() == 0);
}
TEST_CASE("Tokenize EOL", "[lexer]")
{
    std::istringstream input("\n");
    simmips::TokenList tokens = simmips::tokenize(input);
    REQUIRE(tokens.size() == 0);
}
TEST_CASE("Tokenize error", "[lexer]")
{
    std::istringstream input("1(t1)");
    simmips::TokenList tokens = simmips::tokenize(input);
    REQUIRE(tokens.front().value() == "1");
    REQUIRE(tokens.front().type() == simmips::TokenType::STRING);
    REQUIRE(tokens.back().type() == simmips::TokenType::CLOSE_PAREN);
    REQUIRE(tokens.back().value() == ")");
    REQUIRE(tokens.size() == 4);
}
TEST_CASE("Tokenize delim", "[lexer]")
{
    std::istringstream input("\"Kamla Choda\"");
    simmips::TokenList tokens = simmips::tokenize(input);
    REQUIRE(tokens.front().value() == "\"");
    REQUIRE(tokens.front().type() == simmips::TokenType::STRING_DELIM);
    REQUIRE(tokens.back().type() == simmips::TokenType::STRING_DELIM);
    REQUIRE(tokens.size() == 3);
}