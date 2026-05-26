#include "alu.h"
#include "control.h"
#include "simulator.h"

#include <stdio.h>

void setup_control(unsigned int inst, control* ctl) {
#ifdef HYU_ITE2031
// TODO: complete here 
	switch (get_inst_type(inst)) {
	// TODO: complete here
		//인스트럭션 마다 컨트롤 유닛 비트 세팅
	case ADD:
	case SLT:
		ctl->ALUOp    = ARITHMETIC_LOGIC;
		ctl->RegDest  = ASSERT;
		ctl->Jump     = DEASSERT;
		ctl->Branch   = DEASSERT;
		ctl->MemRead  = DEASSERT;
		ctl->MemtoReg = DEASSERT;
		ctl->MemWrite = DEASSERT;
		ctl->ALUSrc   = DEASSERT;
		ctl->RegWrite = ASSERT;
		break;
	case JR:
		ctl->ALUOp    = DONT_CARE;
		ctl->RegDest  = DONT_CARE;
		ctl->Jump     = ASSERT;
		ctl->Branch   = DEASSERT;
		ctl->MemRead  = DEASSERT;
		ctl->MemtoReg = DONT_CARE;
		ctl->MemWrite = DEASSERT;
		ctl->ALUSrc   = DONT_CARE;
		ctl->RegWrite = DEASSERT;
		break;
	case ADDI:
		ctl->ALUOp    = ARITHMETIC_LOGIC;
		ctl->RegDest  = DEASSERT;
		ctl->Jump     = DEASSERT;
		ctl->Branch   = DEASSERT;
		ctl->MemRead  = DEASSERT;
		ctl->MemtoReg = DEASSERT;
		ctl->MemWrite = DEASSERT;
		ctl->ALUSrc   = ASSERT;
		ctl->RegWrite = ASSERT;
		break;
	case LW:
		ctl->ALUOp    = LWSW;
		ctl->RegDest  = DEASSERT;
		ctl->Jump     = DEASSERT;
		ctl->Branch   = DEASSERT;
		ctl->MemRead  = ASSERT;
		ctl->MemtoReg = ASSERT;
		ctl->MemWrite = DEASSERT;
		ctl->ALUSrc   = ASSERT;
		ctl->RegWrite = ASSERT;
		break;
	case SW:
		ctl->ALUOp    = LWSW;
		ctl->RegDest  = DONT_CARE;
		ctl->Jump     = DEASSERT;
		ctl->Branch   = DEASSERT;
		ctl->MemRead  = DEASSERT;
		ctl->MemtoReg = DONT_CARE;
		ctl->MemWrite = ASSERT;
		ctl->ALUSrc   = ASSERT;
		ctl->RegWrite = DEASSERT;
		break;
	case BEQ:
		ctl->ALUOp    = BRANCH;
		ctl->RegDest  = DONT_CARE;
		ctl->Jump     = DEASSERT;
		ctl->Branch   = ASSERT;
		ctl->MemRead  = DEASSERT;
		ctl->MemtoReg = DONT_CARE;
		ctl->MemWrite = DEASSERT;
		ctl->ALUSrc   = DEASSERT;
		ctl->RegWrite = DEASSERT;
		break;
	case J:
	case JAL:
		ctl->ALUOp    = DONT_CARE;
		ctl->RegDest  = DONT_CARE;
		ctl->Jump     = ASSERT;
		ctl->Branch   = DEASSERT;
		ctl->MemRead  = DEASSERT;
		ctl->MemtoReg = DONT_CARE;
		ctl->MemWrite = DEASSERT;
		ctl->ALUSrc   = DONT_CARE;
		ctl->RegWrite = DEASSERT;
		break;
	default: //nop, syscall 나머지들
		ctl->ALUOp    = DONT_CARE;
		ctl->RegDest  = DONT_CARE;
		ctl->Jump     = DEASSERT;
		ctl->Branch   = DEASSERT;
		ctl->MemRead  = DEASSERT;
		ctl->MemtoReg = DONT_CARE;
		ctl->MemWrite = DEASSERT;
		ctl->ALUSrc   = DONT_CARE;
		ctl->RegWrite = DEASSERT;
		break;
	}
#endif //HYU_ITE2031
}

void print_IFID_control(IFID_reg reg) {
	printf("----------");
}

void print_IDEX_control(IDEX_reg reg) {
	printf("%s%c--%c%c%c%c%c", reg.ALUOp == 0 ? "00" : reg.ALUOp == 1 ? 
			"01" : reg.ALUOp == 2 ? "10" : "XX",
			reg.RegDest == DONT_CARE ? 'X' : reg.RegDest == ASSERT ? '1' : '0',
			reg.MemRead == DONT_CARE ? 'X' : reg.MemRead == ASSERT ? '1' : '0',
			reg.MemtoReg == DONT_CARE ? 'X' : reg.RegDest == ASSERT ? '1' : '0',
			reg.MemWrite == DONT_CARE ? 'X' : reg.MemWrite == ASSERT ? '1' : '0',
			reg.ALUSrc == DONT_CARE ? 'X' : reg.ALUSrc == ASSERT ? '1' : '0',
			reg.RegWrite == DONT_CARE ? 'X' : reg.RegWrite == ASSERT ? '1' : '0');
}

void print_EXMEM_control(EXMEM_reg reg) {
	printf("--%c--%c%c%c-%c", 
			reg.RegDest == DONT_CARE ? 'X' : reg.RegDest == ASSERT ? '1' : '0',
			reg.MemRead == DONT_CARE ? 'X' : reg.MemRead == ASSERT ? '1' : '0',
			reg.MemtoReg == DONT_CARE ? 'X' : reg.RegDest == ASSERT ? '1' : '0',
			reg.MemWrite == DONT_CARE ? 'X' : reg.MemWrite == ASSERT ? '1' : '0',
			reg.RegWrite == DONT_CARE ? 'X' : reg.RegWrite == ASSERT ? '1' : '0');
}

void print_MEMWB_control(MEMWB_reg reg) {
	printf("--%c---%c--%c", 
			reg.RegDest == DONT_CARE ? 'X' : reg.RegDest == ASSERT ? '1' : '0',
			reg.MemtoReg == DONT_CARE ? 'X' : reg.RegDest == ASSERT ? '1' : '0',
			reg.RegWrite == DONT_CARE ? 'X' : reg.RegWrite == ASSERT ? '1' : '0');
}
