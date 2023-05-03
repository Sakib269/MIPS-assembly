#include "Parser.hpp"
#include "catch.hpp"
#include "Lexer.hpp"
#include "Token.hpp"
#include <sstream>
#include <ostream>

using namespace simmips;

TEST_CASE("ParseError")
{
	SECTION("no error")
	{
		// Test creating a ParseError object with no error.
		ParseError no_error;
		REQUIRE_FALSE(no_error);  // Should evaluate to false.
		REQUIRE(no_error.message().empty());  // Should return an empty string.
	}

	SECTION("with error")
	{
		// Test creating a ParseError object with an error message.
		ParseError with_error;
		with_error.set("Unexpected token.");
		REQUIRE(with_error);  // Should evaluate to true.
		REQUIRE(with_error.message() == "Unexpected token.");  // Should return the error message.
	}

	SECTION("empty error message")
	{
		// Test creating a ParseError object with an empty error message.
		ParseError empty_error;
		empty_error.set("");
		// REQUIRE(empty_error);  // Should evaluate to true.
		REQUIRE(empty_error.message().empty());  // Should return an empty string.
	}

	SECTION("default constructor")
	{
		// Test creating a ParseError object with the default constructor.
		ParseError default_error;
		REQUIRE_FALSE(default_error);  // Should evaluate to false.
		REQUIRE(default_error.message().empty());  // Should return an empty string.
	}

	SECTION("set multiple errors")
	{
		// Test setting multiple errors on a single ParseError object.
		ParseError multiple_errors;
		multiple_errors.set("Unexpected token.");
		REQUIRE(multiple_errors);  // Should evaluate to true.
		REQUIRE(multiple_errors.message() == "Unexpected token.");  // Should return the first error message.
		multiple_errors.set("Undefined variable.");
		REQUIRE(multiple_errors);  // Should evaluate to true.
		REQUIRE(multiple_errors.message() == "Undefined variable.");  // Should return the second error message.
	}

}
TEST_CASE("ParseError 2")
{
	ParseError multiple_errors;
	std::stringstream ss("# A test file of data declarations only\n\t.data\n length:  \n .word 1,2,3 \n var2: .half 12");
	simmips::TokenList tokens = simmips::tokenize(ss);
	multiple_errors = simmips::parse(tokens);
	REQUIRE(multiple_errors == false);

}
TEST_CASE("ParseError 3")
{
	ParseError multiple_errors;
	std::stringstream ss("# A test file of data declarations only\n\t.data\n length:  \n .word 1,2,3 \n var2: .half 12");
	simmips::TokenList tokens = simmips::tokenize(ss);
	multiple_errors = simmips::parse(tokens);
	REQUIRE(multiple_errors == false);
}
TEST_CASE("ParseError 4")
{
	ParseError multiple_errors;
	std::stringstream ss("# A test file of data declarations only\n\t.data\n length:\n var2:  12");
	simmips::TokenList tokens = simmips::tokenize(ss);
	multiple_errors = simmips::parse(tokens);
	REQUIRE(multiple_errors == true);
}
TEST_CASE("ParseError 5")
{
	ParseError multiple_errors;
	std::stringstream ss("# A test file of data declarations only\n\t.data\n length:  \nvar2: .space -10");
	simmips::TokenList tokens = simmips::tokenize(ss);
	multiple_errors = simmips::parse(tokens);
	REQUIRE(multiple_errors == true);
}
TEST_CASE("ParseError 6")
{
	ParseError multiple_errors;
	std::stringstream ss("# A test file of data declarations only\n\t.data\n length = -129 \n var1: .byte length");
	simmips::TokenList tokens = simmips::tokenize(ss);
	multiple_errors = simmips::parse(tokens);
	REQUIRE(multiple_errors == true);
}
TEST_CASE("ParseError 7")
{
	ParseError multiple_errors;
	std::stringstream ss("# A test file of data declarations only\n\t.data\nvar2: .space -10");
	simmips::TokenList tokens = simmips::tokenize(ss);
	multiple_errors = simmips::parse(tokens);
	REQUIRE(multiple_errors == true);
}
TEST_CASE("ParseError 8")
{
	ParseError multiple_errors;
	std::stringstream ss;
	ss << "# Example program to compute the sum of squares from Jorgensen [2016]\n"
		"\n"
		"#---------------------------------------------------------------\n"
		"# data declarations\n"
		"\n"
		".data\n"
		"n:         .word 10\n"
		"sumOfSquares:   .word 0\n"
		"\n"
		"#---------------------------------------------------------------\n"
		"# the program\n"
		"\n"
		".text\n"
		"main:\n"
		"    lw $t0,n\n"
		"    li $t1,1\n"
		"    li $t2,0\n"
		"\n"
		"sumLoop:\n"
		"    mul $t3, $t1, $t1\n"
		"    add $t2, $t2, $t3\n"
		"    add $t1, $t1, 1\n"
		"    ble $t1, $t0, sumLoop\n"
		"    sw  $t2, sumOfSquares\n"
		"\n"
		"end:\n"
		"    j end\n";
	simmips::TokenList tokens = simmips::tokenize(ss);
	multiple_errors = simmips::parse(tokens);
	REQUIRE(multiple_errors == false);
}
TEST_CASE("ParseError 9")
{
	ParseError multiple_errors;
	std::stringstream ss;
	ss << "# Example program to compute the sum of squares from Jorgensen [2016]\n"
		"\n"
		"#---------------------------------------------------------------\n"
		"# data declarations\n"
		"\n"
		".data\n"
		"n:         .byte 10 random\n"
		"sumOfSquares:   .word 0\n"
		"\n"
		"#---------------------------------------------------------------\n"
		"# the program\n"
		"\n"
		"main:\n"
		"    lw $t0,n\n"
		"    li $t1,1\n"
		"    li $t2,0\n"
		"\n"
		"sumLoop:\n"
		"    mul $t3, $t1, $t1\n"
		"    add $t2, $t2, $t3\n"
		"    add $t1, $t1, 1\n"
		"    ble $t1, $t0, sumLoop\n"
		"    sw  $t2, sumOfSquares\n"
		"\n"
		"end:\n"
		"    j end\n";
	simmips::TokenList tokens = simmips::tokenize(ss);
	multiple_errors = simmips::parse(tokens);
	REQUIRE(multiple_errors == true);
}
TEST_CASE("ParseError 10")
{
	ParseError multiple_errors;
	std::stringstream ss;
	ss << "# Example program to compute the sum of squares from Jorgensen [2016]\n"
		"\n"
		"#---------------------------------------------------------------\n"
		"# data declarations\n"
		"\n"
		".data\n"
		"n:         .word 10\n"
		"sumOfSquares:   .word 0\n"
		"\n"
		"#---------------------------------------------------------------\n"
		"# the program\n"
		"\n"
		".text\n"
		"main:\n"
		"    lw $t0,n\n"
		"    li $t1,1\n"
		"    li $t2,0\n"
		"\n"
		"sumLoop:\n"
		"    mul $t3, $t1, $t1\n"
		"    add $t2, $t2, $32\n"  
		"    add $t1, $t1, 1\n"
		"    ble $t1, $t0, sumLoop\n"
		"    sw  $t2, sumOfSquares\n"
		"\n"
		"end:\n"
		"    j end\n";
	simmips::TokenList tokens = simmips::tokenize(ss);
	multiple_errors = simmips::parse(tokens);
	REQUIRE(multiple_errors == true);
}
TEST_CASE("ParseError 11")
{
	ParseError multiple_errors;
	std::stringstream ss;
	ss << "# a test for basic data movement\n"
		"\n"
		".data\n"
		"avar:   .word   0\n"
		"bvar:   .half   1\n"
		"cvar:   .byte   3\n"
		"\n"
		".text\n"
		"main:\n"
		"    li $t0, 45\n"
		"    lw $t1, avar\n"
		"    lh $t2, bvar\n"
		"    lb $t2, cvar\n"
		"    sw $t1, avar\n"
		"    sh $t2, bvar\n"
		"    sb $t2, cvar\n"
		"\n"
		"    move $t0, $0\n";
	simmips::TokenList tokens = simmips::tokenize(ss);
	multiple_errors = simmips::parse(tokens);
	REQUIRE(multiple_errors == false);
}
TEST_CASE("ParseError 12")
{
	ParseError multiple_errors;
	std::stringstream ss;
	ss << "# a test of basic arithmetic operations\n"
		"\n"
		".data\n"
		"x:    .word   1\n"
		"y:    .word   1\n"
		"z:    .space  4\n"
		"\n"
		".text\n"
		"main:\n"
		"    lw      $t0, x\n"
		"    lw      $t1, y\n"
		"    add     $t2, $t0, $t1\n"
		"    add     $t2, $t0, 2\n"
		"    addu    $t2, $t0, $t1\n"
		"    addu    $t2, $t0, 2\n"
		"    sub     $t2, $t0, $t1\n"
		"    sub     $t2, $t0, 2\n"
		"    subu    $t2, $t0, $t1\n"
		"    subu    $t2, $t0, 2\n"
		"    mul     $t2, $t0, $t1\n"
		"    mul     $t2, $t0, 2\n"
		"    mulo    $t2, $t0, $t1\n"
		"    mulo    $t2, $t0, 2\n"
		"    mulou   $t2, $t0, $t1\n"
		"    mulou   $t2, $t0, 2\n"
		"    mult    $t0, $t1\n"
		"    multu   $t0, $t1\n"
		"    div     $t2, $t0, $32\n"
		"    div     $t2, $t0, 2\n"
		"    divu    $t2, $t0, $t1\n"
		"    divu    $t2, $t0, 2\n"
		"    div     $t0, $t1\n"
		"    divu    $t0, $t1\n"
		"    rem     $t2, $t0, $t1\n"
		"    rem     $t2, $t0, 2\n"
		"    remu    $t2, $t0, $t1\n"
		"    remu    $t2, $t0, 2\n"
		"    abs     $t0, $t1\n"
		"    neg     $t0, $t1\n"
		"    negu    $t0, $t1\n";
	simmips::TokenList tokens = simmips::tokenize(ss);
	multiple_errors = simmips::parse(tokens);
	REQUIRE(multiple_errors == true);
}
TEST_CASE("ParseError 13")
{
	ParseError multiple_errors;
	std::stringstream ss;
	ss << "# test of basic logical instructions\n"
		"\n"
		".data\n"
		"TRUE = 1\n"
		"FALSE = 0\n"
		"test1:  .word TRUE\n"
		"test2:  .word FALSE\n"
		"\n"
		".text\n"
		"main:\n"
		"    lw      $t0, test1\n"
		"    lw      $t1, test2\n"
		"    and     $t2, $t0, $t1\n"
		"    and     $t2, $t0, TRUE\n"
		"    nor     $t2, $t0, $t1\n"
		"    nor     $t2, $t0, TRUE\n"
		"    not     $t2, $t0\n"
		"    not     $t2, $t0\n"
		"    or      $t2, $t0, $t1\n"
		"    or      $t2, $t0, TRUE\n"
		"    xor     $t2, $t0, $t1\n"
		"    xor     $t2, $t0, TRUE\n";
	simmips::TokenList tokens = simmips::tokenize(ss);
	multiple_errors = simmips::parse(tokens);
	REQUIRE(multiple_errors == false);
}
TEST_CASE("ParseError 14")
{
	ParseError multiple_errors;
	std::stringstream ss;
	ss << "# a test for basic data movement\n"
		"\n"
		".data\n"
		"avar:   .word   0\n"
		"bvar:   .half   1\n"
		"cvar:   .byte   3\n"
		"\n"
		".text\n"
		"main:\n"
		"    li $t0, 45\n"
		"    lw $t1, avar\n"
		"    lh $t2, bvar\n"
		"    lb $t2, cvar\n"
		"    sw $t1, avar\n"
		"    sh $t2, bvar\n"
		"    sb $t2, cvar\n"
		"\n"
		"    move $t0, $0\n";
	simmips::TokenList tokens = simmips::tokenize(ss);
	multiple_errors = simmips::parse(tokens);
	REQUIRE(multiple_errors == false);
}
TEST_CASE("ParseError 15")
{
	ParseError multiple_errors;
	std::stringstream ss;
	ss << "# test of the basic control instructions\n"
		"\n"
		".data\n"
		"x:    .word   1\n"
		"y:    .word   2\n"
		"\n"
		".text\n"
		"main:\n"
		"    lw      $t0, x\n"
		"    lw      $t1, y\n"
		"\n"
		"    beq     $t0, $t0, next1\n"
		"next1:\n"
		"\n"
		"    bne     $t0, $t1, next2\n"
		"next2:\n"
		"\n"
		"    blt     $t0, $t1, next3\n"
		"next3:\n"
		"\n"
		"    ble     $t0, $t0, next4\n"
		"next4:\n"
		"\n"
		"    bgt     $t1, $t0, next5\n"
		"next5:\n"
		"\n"
		"    bge     $t0, $t0, next6\n"
		"next6:\n"
		"\n"
		"end:\n"
		"    j       end\n";
	simmips::TokenList tokens = simmips::tokenize(ss);
	multiple_errors = simmips::parse(tokens);
	REQUIRE(multiple_errors == false);
}
TEST_CASE("ParseError 16")
{
	ParseError multiple_errors;
	std::stringstream ss;
	ss << "# Example program to compute the sum of squares from Jorgensen [2016]\n"
		"\n"
		"#---------------------------------------------------------------\n"
		"# data declarations\n"
		"\n"
		".data\n"
		"n:             .half 10  \n"
		"sumOfSquares:  .word 0\n"
		"\n"
		"#---------------------------------------------------------------\n"
		"# the program\n"
		"\n"
		".text\n"
		"main:\n"
		"    lw  $t0,n\n"
		"    li  $t1,1\n"
		"    li  $t2,0\n"
		"\n"
		"sumLoop:\n"
		"    mul $t3, $t1, $t1\n"
		"    add $t2, $t2, $t3\n"
		"    add $t1, $t1, 1\n"
		"    ble $t1, $t0, sumLoop\n"
		"    sw  $t2, sumOfSquares\n"
		"\n"
		"end:\n"
		"    j end\n";
	simmips::TokenList tokens = simmips::tokenize(ss);
	multiple_errors = simmips::parse(tokens);
	REQUIRE(multiple_errors == false);
}
TEST_CASE("ParseError 17")
{
	ParseError multiple_errors;
	std::stringstream ss;
	ss << "# a test of basic arithmetic operations\n"
		<< ".data\n"
		<< "x: .word 1\n"
		<< "y: .word 1\n"
		<< "z: .space 4\n"
		<< "\n"
		<< ".text\n"
		<< "main:\n"
		<< "div $t2, $t0, $t1\n"
		<< "div $t2, $t0, 2\n"
		<< "divu $t2, $t0, $t1\n"
		<< "divu $t2, $t0, 2\n"
		<< "div $t0, $t1\n"
		<< "divu $t0, $t1\n"
		<< "div $t2, $t0, $t1\n";
		
	simmips::TokenList tokens = simmips::tokenize(ss);
	multiple_errors = simmips::parse(tokens);


	REQUIRE(multiple_errors == false);
}
TEST_CASE("ParseError 18")
{
	ParseError errors;
	std::stringstream ss;
	ss << "# a test of bitwise operations\n"
		"\n"
		".data\n"
		"x:    .word   1\n"
		"y:    .word   1\n"
		"z:    .space  4\n"
		"\n"
		".text\n"
		"main:\n"
		"    lw      $t0, x\n"
		"    lw      $t1, y\n"
		"    and     $t2, $t0, $t1\n"
		"    and     $t2, $t0, 2\n"
		"    or      $t2, $t0, $t1\n"
		"    or      $t2, $t0, 2\n"
		"    xor     $t2, $t0, $t1\n"
		"    xor     $t2, $t0, 2\n"
		"    nor     $t2, $t0, $t1\n"
		"    nor     $t2, $t0, 2\n"
		"    not     $t0, $t1\n";
	simmips::TokenList tokens = simmips::tokenize(ss);
	errors = simmips::parse(tokens);
	REQUIRE(errors == false);
}
TEST_CASE("ParseError 19")
{
	ParseError multiple_errors;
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
	multiple_errors = simmips::parse(tokens);
	REQUIRE(multiple_errors == false);
}
TEST_CASE("ParseError 20")
{
	ParseError multiple_errors;
	std::stringstream ss;
	ss << R"(
        .data
		z = 20
        r1:     .space 4
        r2:     .space 12
        r3:     .space 4
        var:    .word 7

        .text
        main:
            la $t0, $t1
            add $t1, $t2,z
			addu $t1, $t2,z
			sub $t1,$t2,z
			subu $t1,$t2,z
            sw $t1, 0
            sw $t1, $t0
            sw $t1, 4($t0)
            sw $t1, 8(r2)
            sw $t1, r3
    )";
	simmips::TokenList tokens = simmips::tokenize(ss);
	multiple_errors = simmips::parse(tokens);
	REQUIRE(multiple_errors == false);
}
TEST_CASE("ParseError 21")
{
	ParseError multiple_errors;
	std::stringstream ss;
	ss << R"(
    .data
    var0:   .word 0
    var1:   .word 1
    var2:   .word 2
    var3:   .word 3
    .text
    main:
        lw $t0, var0
        lw $t1, var1
        lw $t2, var2
        lw $t3, var3

        beq $t0, $t1, check1
        beq $t0, $t0, check1
        nop
    check1:
        bne $t0, $t0, check2
        bne $t0, $t1, check2
        nop
    check2:
        bgt $t0, $t0, check3
        bgt $t3, $t1, check3
        nop
    check3:
        bge $t0, $t1, check4
        bge $t3, $t2, check4
        nop
    check4:
        blt $t3, $t1, check5
        blt $t1, $t3, check5
        nop
    check5:
        ble $t3, $t1, check6
        ble $t3, $t3, check6
        nop
    check6:
        nop
        j check6
)";
	simmips::TokenList tokens = simmips::tokenize(ss);
	multiple_errors = simmips::parse(tokens);
	REQUIRE(multiple_errors == false);
}
TEST_CASE("ParseError 22")
{
	ParseError multiple_errors;
	std::stringstream ss;
	ss << R"(
    .data
    var0:   .word 0
    var1:   .word 1
    var2:   .word 2
    var3:   .word 3
    .text
    main:
        lw $t0, var0
        lw $t1, var1
        lw $t2, var2
        lw $t3, var3

        beq $t0, $t1, check1
        beq $t0, $t0, check1
        nop
    check1:
        bne $t0, $t0, check2
        bne $t0, $t1, check2
        nop
    check2:
        bgt $t0, $t0, check3
        bgt $t3, $t1, check3
        nop
    check3:
        bge $t0, $t1, check4
        bge $t3, $t2, check4
        nop
    check4:
        blt $t3, $t1, check5
        blt $t1, $t3, check5
        nop
    check5:
        ble $t3, $t1, check6
        ble $t3, $t3, 1check
        nop
    check6:
        nop
        j check6
)";
	simmips::TokenList tokens = simmips::tokenize(ss);
	multiple_errors = simmips::parse(tokens);
	REQUIRE(multiple_errors == true);
}
TEST_CASE("ParseError 23")
{
	ParseError multiple_errors;
	std::stringstream ss;
	ss << R"(
    .data
    var0:   .word 0
    var1:   .word 1
    var2:   .word 2
    var3:   .word 3
    .text
    main:
        lw $t0, var0
        lw $t1, var1
        lw $t2, var2
        lw $t3, var3

        beq $t0, $t1, check1
        beq $t0, $t0, check1
        nop
    check1:
        bne $t0, $t0, check2
        bne $t0, $t1, check2
        nop a
        nop
        j check6
)";
	simmips::TokenList tokens = simmips::tokenize(ss);
	multiple_errors = simmips::parse(tokens);
	REQUIRE(multiple_errors == true);
}
