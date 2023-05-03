
#include "catch.hpp"
#include "VirtualMachine.hpp"
#include "VirtualMachineInterface.hpp"
#include "Parser.hpp"
#include "Lexer.hpp"
#include "Token.hpp"
#include <sstream>
#include <ostream>

using namespace simmips;

TEST_CASE("VirtualMachine basic functionality") {
	simmips::VirtualMachine vm;
	SECTION("Memory size is correctly reported") {
		REQUIRE(vm.getMemorySize() == 1024);
	}

	SECTION("Instruction size is initially zero") {
		REQUIRE(vm.getInstructionSize() == 0);
	}

	SECTION("Reading memory byte at a valid address") {
		REQUIRE_NOTHROW(vm.getMemoryByte(0));
	}

	SECTION("Reading memory byte at an invalid address") {
		REQUIRE_THROWS_AS(vm.getMemoryByte(1024), std::range_error);
	}

	SECTION("Initial source line is zero") {
		REQUIRE(vm.getCurrentSourceLine() == 0);
	}

	SECTION("Initial error state is false") {
		REQUIRE(vm.isError() == false);
	}

	SECTION("No error message when not in error state") {
		REQUIRE(vm.getError() == "");
	}



	// Add more test cases and sections as needed to test other functionalities
}
TEST_CASE("VirtualMachine: value and move semantics", "[VirtualMachine]") {
	// Create a default VirtualMachine and test its state
	simmips::VirtualMachine vm1;
	REQUIRE(vm1.getMemorySize() == 1024);
	REQUIRE(vm1.getInstructionSize() == 0);

	// Create another VirtualMachine and copy the state from vm1
	simmips::VirtualMachine vm2(vm1);
	REQUIRE(vm2.getMemorySize() == 1024);
	REQUIRE(vm2.getInstructionSize() == 0);

	// Modify vm1's state and verify that vm2's state is unchanged

	// Move vm2's state to vm3
	simmips::VirtualMachine vm3(std::move(vm2));
	REQUIRE(vm3.getMemorySize() == 1024);
	REQUIRE(vm3.getInstructionSize() == 0);

	// Verify that vm2's state is undefined
	REQUIRE(vm2.getMemorySize() == 0);
	REQUIRE(vm2.getInstructionSize() == 0);
}
TEST_CASE("vm 10")
{
	VirtualMachine vm;
	std::stringstream ss;
	ss << "# a test of load and store instructions\n"
		"\n"
		".data\n"
		"x:    .word   1\n"
		"y:    .word   1\n"
		"\n"
		".text\n"
		"main:\n"
		"   li $t1, 10\n"
		"    sb      $t0, x\n"
		"    sh      $t0, x\n"
		"    sw      $t0, x\n"
		"    lb      $t0, 10000\n"
		"    lh      $t0, 10000\n"
		"    lw      $t0, 10000\n"
		"    sb      $t0, 10000\n"
		"    sh      $t0, 10000\n"
		"    sw      $t0, 10000\n";
	simmips::TokenList tokens = simmips::tokenize(ss);
	vm = simmips::parseVM(tokens).second;
	vm.step();
	REQUIRE(vm.getInstructionSize() == 10);

}
TEST_CASE("vm 11")
{
	VirtualMachine vm;
	std::stringstream ss(".data\n.text\nmain:\tj main\n");
	simmips::TokenList tokens = simmips::tokenize(ss);
	vm = simmips::parseVM(tokens).second;
	vm.step();
	REQUIRE(vm.getInstructionSize() == 1);

}
TEST_CASE("vm 12")
{
	VirtualMachine vm;
	std::stringstream ss(".data\n\t.space 8\nvar1:\t.word 1\nvar2:\t.word -2\n\n\t.text\nmain:\n\tla $t0, var1\n\n\tlw $t1, 0\n\tlw $t2, $t0\n\tlw $t3, 4($t0)\n\tlw $t4, 4(var1)\n\tlw $t5, var2\n");
	simmips::TokenList tokens = simmips::tokenize(ss);
	vm = simmips::parseVM(tokens).second;
	while (vm.getRegister(RegisterPC) != vm.getInstructionSize() && !vm.isError())
	{
		vm.step();
	}

	REQUIRE(vm.getInstructionSize() == 6);
	REQUIRE(vm.getMemoryByte(8) == 1);

}
TEST_CASE("vm 13")
{
	VirtualMachine vm;
	std::stringstream ss(".data\nA = 0\nB = 1\nC = 2\nD = 4\n\n.text\nmain:\n\tli $t0, 100\n\tli $t1, A\n\tli $t2, B\n\tli $t3, C\n\tli $t4, D\n");
	simmips::TokenList tokens = simmips::tokenize(ss);
	vm = simmips::parseVM(tokens).second;
	while (vm.getRegister(RegisterPC) != vm.getInstructionSize() && !vm.isError())
	{
		vm.step();
	}

	REQUIRE(vm.getInstructionSize() == 5);
	

}
TEST_CASE("vm 14")
{
	VirtualMachine vm;
	std::stringstream ss(".data\nVALUE = 12\nvar:    .word 31\n\n.text\nmain:\n\tlw $t0, var\n\taddu $t1, $t0, VALUE\n\taddu $t2, $t1, $t0\n");
	simmips::TokenList tokens = simmips::tokenize(ss);
	vm = simmips::parseVM(tokens).second;
	while (vm.getRegister(RegisterPC) != vm.getInstructionSize() && !vm.isError())
	{
		vm.step();
	}

	REQUIRE(vm.getInstructionSize() == 3);
	REQUIRE(vm.getMemoryByte(0) == 31);

}
TEST_CASE("vm 15")
{
	VirtualMachine vm;
	std::stringstream ss(".data\nr1:     .space 4\nr2:     .space 12\nr3:     .space 4\nvar:    .word 7\n\n.text\nmain:\n        la $t0, r2\n\tlw $t1, var\n\n\tsw $t1, 0\n\tsw $t1, $t0\n\tsw $t1, 4($t0)\n\tsw $t1, 8(r2)\n\tsw $t1, r3\n");
	simmips::TokenList tokens = simmips::tokenize(ss);
	vm = simmips::parseVM(tokens).second;
	while (vm.getRegister(RegisterPC) != vm.getInstructionSize() && !vm.isError())
	{
		vm.step();
	}

	REQUIRE(vm.getInstructionSize() == 7);


}
TEST_CASE("vm 16")
{
	VirtualMachine vm;
	std::stringstream ss(".data\nVALUE = 4\nVALUE2 = -4\nvar1:   .word 2\nvar2:   .word -2\nvar3:   .word 1073741824 # = 2^30\n\n.text\nmain:\n        lw $t0, var1\n        li $t1, VALUE\n        mult $t0, $t1 # 2*4 = 8\n        mflo $t8\n        mfhi $t9");
	simmips::TokenList tokens = simmips::tokenize(ss);
	vm = simmips::parseVM(tokens).second;
	while (vm.getRegister(RegisterPC) != vm.getInstructionSize() && !vm.isError())
	{
		vm.step();
	}

	REQUIRE(vm.getInstructionSize() == 5);
	REQUIRE(vm.getMemoryByte(0) == 2);

}
TEST_CASE("vm 17")
{
	VirtualMachine vm;
	std::stringstream ss(".data\nVALUE = 3\nvar1:   .word 12\nvar2:   .word 10\n\n.text\nmain:\n        lw $t0, var1\n        lw $t1, var2\n        and $t2, $t0, $t1  \n        and $t2, $t0, VALUE");
	simmips::TokenList tokens = simmips::tokenize(ss);
	vm = simmips::parseVM(tokens).second;
	while (vm.getRegister(RegisterPC) != vm.getInstructionSize() && !vm.isError())
	{
		vm.step();
	}

	REQUIRE(vm.getInstructionSize() == 4);
	REQUIRE(vm.getMemoryByte(0) == 12);


}
TEST_CASE("vm 18")
{
	VirtualMachine vm;
	std::stringstream ss(".data\nVALUE = 2\nvar1:   .word 1\nvar2:   .word 12\nvar3:   .word -1\n\n.text\nmain:\n        lw $t0, var1\n        lw $t1, var2\n        lw $t2, var3\n        sub $t3, $t0, VALUE # 1-2 = -1\n        sub $t4, $t1, $t0 # 12-1 = 11\n        sub $t5, $t2, VALUE # -1-2 = -3");
	simmips::TokenList tokens = simmips::tokenize(ss);
	vm = simmips::parseVM(tokens).second;
	while (vm.getRegister(RegisterPC) != vm.getInstructionSize() && !vm.isError())
	{
		vm.step();
	}

	REQUIRE(vm.getInstructionSize() == 6);
	REQUIRE(vm.getMemoryByte(0) == 1);

}
TEST_CASE("vm 19")
{
	VirtualMachine vm;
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
	vm = simmips::parseVM(tokens).second;
	while (vm.getRegister(RegisterPC) != vm.getInstructionSize() && !vm.isError())
	{
		vm.step();
	}

	REQUIRE(vm.getInstructionSize() == 4);


}
TEST_CASE("vm 29")
{
	VirtualMachine vm;
	std::stringstream ss;
	ss << R"(
    .data
    VALUE = 3
    var1:   .word 12
    var2:   .word 10
    .text
    main:
        lw $t0, var1
        lw $t1, var2
        not $t2, $t0
        not $t2, $t1
        not $t2, VALUE
)";

	simmips::TokenList tokens = simmips::tokenize(ss);
	vm = simmips::parseVM(tokens).second;
	while (vm.getRegister(RegisterPC) != vm.getInstructionSize() && !vm.isError())
	{
		vm.step();
	}

	REQUIRE(vm.getInstructionSize() == 5);
	REQUIRE(vm.getMemoryByte(0) == 12);

}
TEST_CASE("vm 30")
{
	VirtualMachine vm;
	std::stringstream ss;
	ss << R"(
    .data
    .text
    main:
        nop
        j next
        nop
    next:
        nop
        j main
)";

	simmips::TokenList tokens = simmips::tokenize(ss);
	vm = simmips::parseVM(tokens).second;

	REQUIRE(vm.getInstructionSize() == 5);


}
TEST_CASE("vm 31")
{
	VirtualMachine vm;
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
	vm = simmips::parseVM(tokens).second;

	REQUIRE(vm.getInstructionSize() == 24);


}
TEST_CASE("vm 32")
{
	VirtualMachine vm;
	std::stringstream ss;
	ss << R"(.data
n:		.word 10
sumOfSquares:	.word 0
.text
main:
	lw $t0,n
	li $t1,1
	li $t2,0
sumLoop:
	mult $t1, $t1
	mflo $t3
	add $t2, $t2, $t3
	add $t1, $t1, 1
	ble $t1, $t0, sumLoop
	sw  $t2, sumOfSquares
end:
	j end)";

	simmips::TokenList tokens = simmips::tokenize(ss);
	vm = simmips::parseVM(tokens).second;
	REQUIRE(vm.getInstructionSize() == 10);
	REQUIRE(vm.getMemoryByte(0) == 10);


}
TEST_CASE("vm 33")
{
	VirtualMachine vm;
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
	vm = simmips::parseVM(tokens).second;
	while (vm.getRegister(RegisterPC) != vm.getInstructionSize() && !vm.isError())
	{
		vm.step();
	}
	REQUIRE(vm.getInstructionSize() == 6);
	REQUIRE(vm.getMemoryByte(9) == 0);


}
TEST_CASE("vm 34")
{
	VirtualMachine vm;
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
	vm = simmips::parseVM(tokens).second;
	while (vm.getRegister(RegisterPC) != vm.getInstructionSize() && !vm.isError())
	{
		vm.step();
	}
	REQUIRE(vm.getInstructionSize() == 10);

}
TEST_CASE("vm 35")
{
	VirtualMachine vm;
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
	vm = simmips::parseVM(tokens).second;
	while (vm.getRegister(RegisterPC) != vm.getInstructionSize() && !vm.isError())
	{
		vm.step();
	}
	REQUIRE(vm.getInstructionSize() == 10);
	REQUIRE(vm.getMemoryByte(21) == 0);

}