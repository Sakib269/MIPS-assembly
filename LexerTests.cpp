#include "Lexer.hpp"
#include "catch.hpp"
#include "Token.hpp"
#include <sstream>
#include <ostream>
using namespace simmips;
TEST_CASE("Tokenize function works correctly", "[tokenize]")
{
    std::stringstream ss(".data\n  reg1 = 1\n  REG2 = 2\n  MEM3 = -3");
    simmips::TokenList tokens = simmips::tokenize(ss);
    REQUIRE(tokens.size() == 14);
}
TEST_CASE("Tokenize close paren", "[tokenize]")
{
    std::stringstream ss(")kamla(");
    simmips::TokenList tokens = simmips::tokenize(ss);
    REQUIRE(tokens.size() == 1);
}
TEST_CASE("Tokenize nested paren", "[tokenize]")
{
    std::stringstream ss("sad(kamla(achoda))");
    simmips::TokenList tokens = simmips::tokenize(ss);
    REQUIRE(tokens.size() == 8);
}

TEST_CASE("Tokenize string delimiter 2", "[lexer]")
{
    std::istringstream input("one \"This is an example of a string\"");

    simmips::TokenList tokens = simmips::tokenize(input);

    CHECK(tokens.size() == 5);
    REQUIRE(tokens.front().type() == simmips::TokenType::STRING);

    tokens.pop_front();

    REQUIRE(tokens.front().type() == simmips::TokenType::STRING_DELIM);

    tokens.pop_front();

    REQUIRE(tokens.front().type() == simmips::TokenType::STRING);
    CHECK(tokens.front().value() == "This is an example of a string");
    tokens.pop_front();

    REQUIRE(tokens.front().type() == simmips::TokenType::STRING_DELIM);

    tokens.pop_front();
    CHECK(tokens.front().type() == simmips::TokenType::EOL);

}
TEST_CASE("Tokenize equal 3", "[tokenize]")
{
    std::stringstream ss("\"length==10\"\"sad\"");
    simmips::TokenList tokens = simmips::tokenize(ss);
    REQUIRE(tokens.size() == 7);
}
TEST_CASE("Tokenize function works correctly -+", "[tokenize]")
{
    std::stringstream ss(".text\n  lw $t0,  ($t1\n)");
    simmips::TokenList tokens = simmips::tokenize(ss);
    REQUIRE(tokens.size() == 8);
}
TEST_CASE("Tokenize function works correctly 3", "[tokenize]")
{
    std::stringstream ss("# A test file of data declarations only\n    .data\nvar1:   .word 1024               # int var1 = 1024\n\nvar2:   .half 12                 # short var2 = 12\n\nvar3:   .byte 0                  # char var3 = 0\n\nvar4:   .byte 1, 2, 3, 4, 5, 6, 7, 8  # var4 = {1,2,3,4,5,6,7,8}\n\nvar5:   .space 512               # reserve 512 bytes\n\nvar6:   .ascii \"hello\"\n\nvar7:   .asciiz \"goodbye\"\n\n    .text\n");;
    simmips::TokenList tokens = simmips::tokenize(ss);
    REQUIRE(tokens.size() == 50);
}
TEST_CASE("Tokenize function works correctly 10", "[tokenize]")
{
    std::stringstream ss(")");
    simmips::TokenList tokens = simmips::tokenize(ss);
    REQUIRE(tokens.size() == 1);
}
TEST_CASE("Tokenize function works correctly 11", "[tokenize]")
{
    std::stringstream ss("(asdasdas");
    simmips::TokenList tokens = simmips::tokenize(ss);
    REQUIRE(tokens.size() == 3);
}
TEST_CASE("Tokenize function works correctly empty", "[tokenize]")
{
    std::stringstream ss("\tkamla");
    simmips::TokenList tokens = simmips::tokenize(ss);
    REQUIRE(tokens.size() == 2);
}
TEST_CASE("Tokenize function works correctly 6", "[tokenize]")
{
    std::stringstream ss("(def \"12(3)\") ");
    simmips::TokenList tokens = simmips::tokenize(ss);
    REQUIRE(tokens.size() == 7);
}
TEST_CASE("Tokenize function works correctly 4", "[tokenize]")
{
    std::stringstream ss("\"\"");
    simmips::TokenList tokens = simmips::tokenize(ss);
    REQUIRE(tokens.size() == 4);
}
TEST_CASE("Tokenize function works correctly 5", "[tokenize]")
{
    std::stringstream ss("\"shuor er bachha\"");
    simmips::TokenList tokens = simmips::tokenize(ss);
    REQUIRE(tokens.size() == 4);
}
TEST_CASE("Tokenize function works correctly 2", "[tokenize]")
{
    std::stringstream ss("# comment \nfoo # foo comment \n# another comment \n \"not a comment\"");
    simmips::TokenList tokens = simmips::tokenize(ss);
    tokens.back().line();
    REQUIRE(tokens.size() == 6);
}

TEST_CASE("Tokenize string delimiter", "[lexer]")
{
    std::istringstream input("This is a string");
    simmips::TokenList tokens = simmips::tokenize(input);
    REQUIRE(tokens.back().type() == simmips::TokenType::EOL);

    REQUIRE(tokens.size() == 5);
    REQUIRE(tokens.front().type() == simmips::TokenType::STRING);
    REQUIRE(tokens.front().value() == "This");
}
TEST_CASE("Tokenize open parenthesis", "[lexer]")
{
    std::istringstream input("1(t1)");
    simmips::TokenList tokens = simmips::tokenize(input);
    REQUIRE(tokens.size() == 5);
    REQUIRE(tokens.back().type() == simmips::TokenType::EOL);
    
}
TEST_CASE("Tokenize error parenthesis", "[lexer]")
{
    std::istringstream input("((");
    simmips::TokenList tokens = simmips::tokenize(input);
    REQUIRE(tokens.size() == 3);
    REQUIRE(tokens.back().type() == simmips::TokenType::ERROR);

}
TEST_CASE("Tokenize equal sign", "[lexer]")
{
    std::istringstream input("Length = 10");
    simmips::TokenList tokens = simmips::tokenize(input);
    REQUIRE(tokens.size() == 4);
    REQUIRE(tokens.back().type() == simmips::TokenType::EOL);
    REQUIRE(tokens.front().type() == simmips::TokenType::STRING);
    REQUIRE(tokens.back().value() == "");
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
    std::istringstream input("# Should not work \n foo # comment\n # coffee \n kano ke jane \n kamla #kamla ");
    simmips::TokenList tokens = simmips::tokenize(input);
    REQUIRE(tokens.size() == 8);
}
TEST_CASE("Tokenize EOL", "[lexer]")
{
    std::istringstream input("  ");
    simmips::TokenList tokens = simmips::tokenize(input);
    REQUIRE(tokens.size() == 0);
}
TEST_CASE("Tokenize error", "[lexer]")
{
    std::istringstream input("1(t1)");
    simmips::TokenList tokens = simmips::tokenize(input);
    REQUIRE(tokens.front().value() == "1");
    REQUIRE(tokens.front().type() == simmips::TokenType::STRING);
    REQUIRE(tokens.back().type() == simmips::TokenType::EOL);
    REQUIRE(tokens.back().value() == "");
    REQUIRE(tokens.size() == 5);
}
TEST_CASE("Tokenize delim", "[lexer]")
{
    std::istringstream input("\"(Kamla = Choda)\"");
    simmips::TokenList tokens = simmips::tokenize(input);
    REQUIRE(tokens.front().type() == simmips::TokenType::STRING_DELIM);
    REQUIRE(tokens.back().type() == simmips::TokenType::EOL);
    REQUIRE(tokens.size() == 4);
}
TEST_CASE("Tokenize equak", "[lexer]")
{
    std::istringstream input("Shad =");
    simmips::TokenList tokens = simmips::tokenize(input);
    REQUIRE(tokens.back().type() == simmips::TokenType::EOL);
    REQUIRE(tokens.size() == 3);
}
TEST_CASE("Tokenize asd", "[lexer]")
{
    std::stringstream ss(R"(
    .data
    VALUE = 3
    var1:   .word 12
    var2:   .word 10
    .text
    main:
        lw $t0, var1
        lw $t1, var2
        nor $t2, $t0, $t1
        nor $t2, $t0, VALUE
)");
    simmips::TokenList tokens = simmips::tokenize(ss);
    REQUIRE(tokens.back().type() == simmips::TokenType::EOL);
    REQUIRE(tokens.size() == 42);
}
TEST_CASE("Tokenize lala", "[lexer]")
{
    std::stringstream ss;
    ss << R"(
    .data
    .space 8
    var1:   .word 1
    var2:   .word -2

    .text
    main:
        la $t0, var1

        lw $t1, 0
        lw $t2, $t0
        lw $t3, 4($t0)
        lw $t4, 4(var1)
        lw $t5, var2
)";
    simmips::TokenList tokens = simmips::tokenize(ss);
    REQUIRE(tokens.back().type() == simmips::TokenType::EOL);
    REQUIRE(tokens.size() == 53);
}
TEST_CASE("Tokenize lalaland", "[lexer]")
{
    std::stringstream ss;
    ss << R"(
    .data
    .space 8
    var1:   .word 1
    var2:   .word -2

    .text
    main:
        la $t0, var1
        lw $t1, 0
        lw $t2, $t0
)";
    simmips::TokenList tokens = simmips::tokenize(ss);
    REQUIRE(tokens.back().type() == simmips::TokenType::EOL);
    REQUIRE(tokens.size() == 32);
}