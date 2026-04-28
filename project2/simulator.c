/* Project 2: ITE2031 MIPS Simulator */

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "mem.h"
#include "loader.h"
#include "simulator.h"

int main(int argc, char *argv[]) {
	unsigned int inst, cycles;
	state_info state;
	field_info fields;
	FILE* in_file;

	if (argc != 2) {
		printf("error: usage: %s <machine-code file>\n", argv[0]);
		exit(1);
	}

	in_file = fopen(argv[1], "r");
	if (in_file == NULL) {
		printf("error: can't open file %s", argv[1]);
		perror("fopen");
		exit(1);
	}

	memset(state.regs, 0, sizeof(state.regs));

	/* Phase-1 map each section to memory
		 load text and data section into state.text and state.data, respectively */
	if (load_sections(in_file, &state))//.mc파일을 text랑 data에 로드
		goto EXIT_ON_ERRORS;

	/* TODO: Phase-2 $gp, $sp, $fp initialization */
	state.pc = TEXT_SECTION_START;
	state.regs[28] = GLOBAL_POINT_START;
	state.regs[29] = STACK_START;
	state.regs[30] = STACK_START;

	/* TODO: Phase-3 start simulator by calling main() */
	for (cycles = 0, inst = NOP_INST; get_op_type(inst) != SYSCALL; cycles++) {
		fetch(&state, &inst);
		decode(inst, &fields);
		execute(inst, &fields, &state);
		print_state(&state, cycles);
	}//syscall나올때 까지 반복
	
EXIT_ON_ERRORS:
	if (in_file) {
		fclose(in_file);
	}

	return 0;
}

void fetch(state_info* state, unsigned int* inst) {
	// TODO: complete here
	*inst = inst_fetch(state, state->pc);
	state->pc +=4;
}

void decode(const unsigned int inst, field_info* fields) {
	// TODO: complete here
	//머신코드를 각각 분해해서 각각의 필드에 따로 담아준다
	//이유는 이렇게 분해해놓고 나중에 쉽게 꺼내 쓰기 위함
	fields->opcode = inst >> 26;
    fields->rs     = (inst >> 21) & 0x1F;
    fields->rt     = (inst >> 16) & 0x1F;
    fields->rd     = (inst >> 11) & 0x1F;
    fields->shamt  = (inst >> 6)  & 0x1F;
    fields->func   = inst & 0x3F;
    fields->imm    = sign_extend((int)(inst & 0xFFFF));
    fields->addr   = inst & 0x3FFFFFF;
}

static inline unsigned int get_address(const field_info* fields, const state_info* state) {
	// TODO: complete here
	return state->regs[fields->rs] + fields->imm;
}

void execute(const unsigned int inst, const field_info* fields, state_info* state) {
	unsigned int word;
	switch (get_op_type(inst)) {
	// TODO: complete here
		//R-type
		case ADD:
			state->regs[fields->rd] = state->regs[fields->rs] + state->regs[fields->rt];
			break;
		case SLT:
			state->regs[fields->rd] = ((int)state->regs[fields->rs] < (int)state->regs[fields->rt]) ? 1 : 0;
			break;
		case NOR:
			state->regs[fields->rd] = ~(state->regs[fields->rs] | state->regs[fields->rt]);
			break;
		case JR:
			state->pc = state->regs[fields->rs];
			break;
		case NOP:
			break;
		//J-type
		case J:	//타겟은 26비트에서 2쉬프트를 통해 28비트로 만들어주고
				//나머지 4비트는 pc에서 상위 4비트를 가져와서 32비트 값을 만들어준다.
			state->pc = (state->pc & 0xF0000000) | (fields->addr << 2);
			break;
		case JAL:	//작업이 끝나고 돌아올 리턴 어드레스를 저장해주고
					//점프한다.
			state->regs[31] = state->pc;
			state->pc = (state->pc & 0xF0000000) | (fields->addr << 2);
			break;
		//I-type
		case ADDI:
			state->regs[fields->rt] = state->regs[fields->rs]+fields->imm;
			break;
		case LW:{//주소 받아와서 해당 주소값을 인덱스로 변환해서 데이터 섹션에서 데이터를 가져와 rt필드에 로드
			//mem.c에 data_load함수를 사용하려 했는데 함수를 사용해서 1바이트씩 받아오지 않고
			//한번에 unsigned int*로 한번에 해당 데이터 주소의 4바이트 값을 읽어오도록함
			unsigned int addr = get_address(fields, state);
    		word = *((unsigned int*) &state->data[addr - DATA_SECTION_START]);
			state->regs[fields->rt] = word;
			break;
		}
		case SW:{//rt필드에 저장된 데이터를 데이터 섹션의 인덱스를 계산해서 데이터 섹션에 저장
			//lw와 동일하게 data_store를 사용하지 않고 unsigned int* 캐스팅을 통해 한 번에 4바이트 데이터를 저장하도록 함
			unsigned int addr = get_address(fields, state);
			*((unsigned int*) &state->data[addr - DATA_SECTION_START]) = state->regs[fields->rt];
			break;
		}
		case BEQ://rs필드의 값과 rt필드의 값이 같으면 imm값은 워드값이라 4곱해서 현재 pc랑 계산해서 목적지로 이동
			if(state->regs[fields->rs] == state->regs[fields->rt])
				state->pc =state->pc + (fields->imm <<2);
			break;
		//syscall
		case SYSCALL: 
			break;
			
	}
}

void print_state(state_info* state, unsigned int cycles) {
	int i, j;
	printf("\n@@@\nstate at cycle %d\n", cycles);
	printf("  pc: 0x%08X\n", state->pc);
	printf("  .data:\n");
	for (i = 0; i < state->data_len; i += 4) {
		printf("    mem[0x%08X]: %8X\n", 
				DATA_SECTION_START + i, *((int*) &state->data[i]));
	}
	printf("  registers:\n");
	for (i = 0; i < NUM_REGS >> 2; i++) {
		printf("   ");
		for (j = 0; j < 4; j++) {
			printf(" regs[%02d]: %8X", (i << 2) + j, state->regs[(i << 2) + j]);
		}
		printf("\n");
	}
	printf("end state\n");
}

int get_op_type(const unsigned int inst) {
	unsigned int opcode, func;
	opcode = inst >> 26;
	func = inst & 0x3F;
	switch (opcode) {
		case 2:
			return J;
		case 3:
			return JAL;
		case 4: // I-type: beq
			return BEQ;
		case 8: // I-type: addi
			return ADDI;
		case 0x23:
			return LW;
		case 0x2B: // I-type: sw
			return SW;
		case 0:
			switch (func) {
				case 0:
					return NOP;
				case 8:
					return JR;
				case 0xC:
					return SYSCALL;
				case 0x20:
					return ADD;
				case 0x27:
					return NOR;
				case 0x2A:
					return SLT;
			}
		default:
			return UNDEFINED;
	}
}
