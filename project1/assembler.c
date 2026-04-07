/* Project 1: Assembler code fragment */

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LEN 1000
#define MAX_NAME_LEN 8
#define MAX_DATA	50
#define MAX_INST 50
#define MAX_SYMBOLS 50

#define R_TYPE 0
#define I_TYPE 1
#define J_TYPE 2
#define PSUEDO 3

#define text_base_add 0x00400000 //텍스트 섹션 베이스 주소
#define data_base_add 0x10000000 //데이터 섹션 베이스 주소
#define gp_base_add 0x10008000 //gp 베이스 주소

struct symbol {
	char name[MAX_NAME_LEN];
	int offset;
};

const char* reg_names[32] = { "$zero", "$at", "$v0", "$v1",
    "$a0", "$a1", "$a2", "$a3",
    "$t0", "$t1", "$t2", "$t3", "$t4", "$t5", "$t6", "$t7",
    "$s0", "$s1", "$s2", "$s3", "$s4", "$s5", "$s6", "$s7",
    "$t8", "$t9", "$k0", "$k1", "$gp", "$sp", "$fp", "$ra"};

/* Symbol tables for data and instrunctions */
int n_dsym, n_isym;
struct symbol dsym[MAX_SYMBOLS], isym[MAX_SYMBOLS];

/* data and text sections */
int n_data, n_inst;
unsigned int data[MAX_DATA], text[MAX_INST];

int get_type(char*);
int read_and_parse(FILE*, int*, char*, char*, 
		char*, char*, char*, char*, char*);
int regnum(char*);
int find_sym(struct symbol*, int, char*);
int gp_offset(struct symbol*, int, char*);
int pc_offset(struct symbol*, int, char*, int);
int psuedo_offset(struct symbol*, int, char*);
unsigned int encode(int, char*, char*, char*, char*, char*);
void print_fields(unsigned);

int main(int argc, char *argv[]) {
	int i, is_data_section;
	char *inFile, *outFile;
	FILE *inFilePtr, *outFilePtr;

	char label[MAX_NAME_LEN], value[MAX_NAME_LEN], opcode[MAX_NAME_LEN], 
			 rd[MAX_NAME_LEN], rs[MAX_NAME_LEN], rt[MAX_NAME_LEN],
			 imm[MAX_NAME_LEN];

	if (argc != 3) {
		printf("error: usage: %s <assembly-code-file> <machine-code-file>\n",
				argv[0]);
		exit(1);
	}

	inFile = argv[1];
	outFile = argv[2];

	inFilePtr = fopen(inFile, "r");
	if (inFilePtr == NULL) {
		printf("error in opening %s\n", inFile);
		exit(1);
	}
	outFilePtr = fopen(outFile, "w");
	if (outFilePtr == NULL) {
		printf("error in opening %s\n", outFile);
		exit(1);
	}

	/* initialization of data structures */
	/* we will parse two sections; .data and .text
		 and manage infomation into two separate tables.
		 is_data_section indicates that the assembly was in
		 whether .data section or not. */
	is_data_section = 0;

	/* symbol tables for .data and .text */
	n_dsym = n_isym = 0; // index for each table
	memset(dsym, 0, sizeof(struct symbol) * MAX_SYMBOLS);
	memset(isym, 0, sizeof(struct symbol) * MAX_SYMBOLS);

	/* byte offset for the section; .data and .text repsectively. */
	n_data = n_inst = 0; // byte offset (or address) for each section
	memset(data, 0, sizeof(int) * MAX_DATA);
	memset(text, 0, sizeof(int) * MAX_INST);

	/* TODO: Phase-1 label detection 
	 	       using read_and_parse() to build symbol tables. 
	         dsym is for data symbols and isym is for text symbols. */
			 //phase-1에서 사용하는 n_data, n_inst는 바이트 오프셋을 계산하는 용으로 사용
	n_data = n_inst = 0;
	while (read_and_parse(inFilePtr, &is_data_section,
				label, value, opcode, rd, rs, rt, imm)) {//줄마다 돌면서 파싱
		
		if (label[0] != '\0') {//label이 있는 줄일때만 라벨 array에 저장
			//label을 따로 저장하는 이유: beq할때 label로 분기 주소 연산할때 쓰려고
			if (is_data_section) {//.data의 label저장
				//중복 라벨error
				if (find_sym(dsym, n_dsym, label) != -1) {
					exit(1);
				}
				strcpy(dsym[n_dsym].name, label);
				dsym[n_dsym].offset = data_base_add + n_data;//절대주소로 저장
				n_dsym++;
			} else {//.text의 label저장
				//중복 라벨error
				if (find_sym(isym, n_isym, label) != -1) {
					exit(1);
				}
				strcpy(isym[n_isym].name, label);
				isym[n_isym].offset = text_base_add + n_inst;
				n_isym++;
			}
		}

		if (is_data_section) {
			if (value[0] != '\0') {//데이터가 있는 줄마다 4바이트씩 주소 증가
				n_data +=4;
			}
		}else {
			if (opcode[0] != '\0') {//인스트럭션당 4바이트씩 주소 증가
				n_inst += 4;
			}
		}
		
	}

	/* this is how to rewind the file ptr so that you start reading from the
		 beginning of the file */
	n_data = n_inst = 0;
	rewind(inFilePtr);

	/* TODO: Phase-2 generate machine codes
	         information is encoded into two section; data[] and text[] */
			 //phase-2에서 사용하는 n_data, n_inst는 배열 인덱스 용으로 사용
	while (read_and_parse(inFilePtr, &is_data_section, 
				label, value, opcode, rd, rs, rt, imm)) {
		
		if (is_data_section) {
			if (value[0] != '\0') {//파싱된 value값이 있을경우
				data[n_data] = (unsigned int)atoi(value);//문자열을 정수로 바꾸고 항상 양수만
				n_data ++;//데이터 섹션에서 들어온 데이터 섹션 값 데이터배열에 저장
			}
		}else{
			if(opcode[0]!='\0'){//instruction인 경우에만
				//encode함수를 통해 머신코드로 translate
				//보내주는 pc값은 절대주소
				//n_inst가 인덱스고 instruction은 word단위 임으로 *4해서 절대주소만들기
				//머신코드로 변환된 인스트럭션 저장
				text[n_inst]=encode(text_base_add + n_inst*4,opcode, rs, rt, rd, imm);
				n_inst++;
			}
		}
		
	}

	/* TODO: Phase-3 write each section to outfile
		       put each binary in the section into the out file.
					 The text section should be followed by data. */
	fprintf(outFilePtr, "%d\n", n_inst);//instruction 갯수
	fprintf(outFilePtr, "%d\n", n_data);//data 갯수

	for (i = 0; i < n_inst; i++) {//instruction machine code 출력
    	fprintf(outFilePtr, "%u\n", text[i]);
	}
	for (i = 0; i < n_data; i++) {
    	fprintf(outFilePtr, "%u\n", data[i]); //data 출력
	}
	/* if you want to verify all fields in the machine language */

	for (i = 0; i < n_inst; i++) {
		print_fields(text[i]);
	}

	if (inFilePtr) {
		fclose(inFilePtr);
	}
	if (outFilePtr) {
		fclose(outFilePtr);
	}
	return 0;
}

/*
 * Read and parse a line of the assembly-language file. 
 * is_data_section is returned to indicate whther 
 * the section is data or text.
 * Parsed fields are returned in label, opcode, rd, rs, rt, imm 
 * (these strings must have memory already allocated to them).
 *
 * Return values:
 *     0 if reached end of file
 *     1 if all went well
 *
 * exit(1) if line is too long.
 */
int read_and_parse(FILE* inFilePtr, int* is_data_section,
		char* label, char* value,
		char* opcode, char* rd, char* rs, char* rt, char* imm)
{
	char line[MAX_LINE_LEN];
	char *ptr, *pos;

	/* clear prior result */
	label[0] = value[0] = opcode[0] 
		= rd[0] = rs[0] = rt[0] = imm[0] = '\0';

READ_NEXT:
	/* read the line from the assembly-language file */
	if (!fgets(line, MAX_LINE_LEN, inFilePtr)) {
		/* reached end of file */
		return 0;
	}

	/* check for line too long (by looking for a \n) */
	if (!strchr(line, '\n')) {
		/* line too long */
		printf("error: line too long\n");
		exit(1);
	}

	/* Removing comments */
	if ((pos = strchr(line, '#'))) {
		*pos = '\0';
	}

	ptr = line;
	/* Section names */
	if (strstr(ptr, ".data")) {
		/* no assembly language to parse on this line */
		*is_data_section = 1;
		goto READ_NEXT;
	} else if (strstr(ptr, ".text")) {
		/* no assembly language to parse on this line */
		*is_data_section = 0;
		goto READ_NEXT;
	}

	/* Labels */
	if (sscanf(ptr, "%[^:\t\n\r ]", label)) {
		ptr += strlen(label);
		ptr++;
	}

	if (*is_data_section) {
		if ((pos = strstr(ptr, ".word"))) {
			/* Skip .word */
			ptr = (pos + 5);
		}

		/* Immediate values in the data section */
		sscanf(ptr, "%*[\t\n\r ]%[^\t\n\r ]", value);
		if (!strlen(value)) {
			goto READ_NEXT;
		}
	} else {
		/* Assembly languages */
		sscanf(ptr, "%*[\t\n\r ]%[^\t\n\r ]", opcode);
		if (!strlen(opcode)) 
			goto READ_NEXT;

		ptr = strstr(ptr, opcode) + strlen(opcode);
		switch (get_type(opcode)) {
			case R_TYPE:
				if (!strcmp(opcode, "jr")) {
					sscanf(ptr, "%*[\t\n\r ]%[^\t\n\r ]", rs);
				} else {
					sscanf(ptr, "%*[\t\n\r ]%[^\t\n\r, ],%*[\t\n\r ]"
							"%[^\t\n\r, ],%*[\t\n\r ]%[^\t\n\r ]", rd, rs, rt);
				}
				break;
			case I_TYPE:
				if (!strcmp(opcode, "lw") || !strcmp(opcode, "sw")) {
					sscanf(ptr, "%*[\t\n\r ]%[^\t\n\r, ],%*[\t\n\r ]%[^(](%[^)]", 
							rt, imm, rs);
				} else if (!strcmp(opcode, "li")) {
					sscanf(ptr, "%*[\t\n\r ]%[^\t\n\r, ],%*[\t\n\r ]"
							"%[^\t\n\r, ]", rt, rs);
				} else if (!strcmp(opcode, "beq")) {
					sscanf(ptr, "%*[\t\n\r ]%[^\t\n\r, ],%*[\t\n\r ]"
							"%[^\t\n\r, ],%*[\t\n\r ]%[^\t\n\r ]", rs, rt, imm);
				} else {
					sscanf(ptr, "%*[\t\n\r ]%[^\t\n\r, ],%*[\t\n\r ]"
							"%[^\t\n\r, ],%*[\t\n\r ]%[^\t\n\r ]", rt, rs, imm);
				}
				break;
			case J_TYPE:
				sscanf(ptr, "%*[\t\n\r ]%[^\t\n\r ]", imm);
				break;
		}
	}
	return 1;
}

/* This is a helper function to indicate MIPS instruction type */
int get_type(char* opcode) {
	if (!strcmp(opcode, "add")) {
		return R_TYPE;
	} else if (!strcmp(opcode, "slt")) {
		return R_TYPE;
	} else if (!strcmp(opcode, "nor")) {
		return R_TYPE;
	} else if (!strcmp(opcode, "jr")) {
		return R_TYPE;
	} else if (!strcmp(opcode, "addi")) {
		return I_TYPE;
	} else if (!strcmp(opcode, "lw")) {
		return I_TYPE;
	} else if (!strcmp(opcode, "sw")) {
		return I_TYPE;
	} else if (!strcmp(opcode, "beq")) {
		return I_TYPE;
	} else if (!strcmp(opcode, "j")) {
		return J_TYPE;
	} else if (!strcmp(opcode, "jal")) {
		return J_TYPE;
	} else if (!strcmp(opcode, "nop")) {
		return R_TYPE;
	} else if (!strcmp(opcode, "li")) {
		return I_TYPE;
	} else if (!strcmp(opcode, "syscall")) {
		return R_TYPE;
	}
	printf("error: opcode 에러 %s\n", opcode);
	exit(1);
	return 0;
}

/* This is a helper function to translate a register name
	 into a register number. i.e., $zero to 0 */
int regnum(char* string) {
	int i;
	if (string[0] != '$')
		return -1;

	for (i = 0; i < 32; i++) {
		if (!strcmp(string, reg_names[i])) {
			return i;
		}
	}
	exit(1);//이상한 레지스터 쓰면 에러처리
	return -1;
}

/* Find a label in the symbol table and return its index. 
	 If no label found, it returns -1. */
int find_sym(struct symbol* symbols, int n_symbols, char* name) {
	// TODO: complete here
	//받은 symnol이름으로 인덱스 찾고 인덱스 return
	for (int i = 0; i < n_symbols; i++) {
		if (!strcmp(symbols[i].name, name)) {
			return i;
		}
	}
	return -1;
}

/* For lw and sw instructions, used to encode the immediate field 
	 with the given label. */
int gp_offset(struct symbol* symbols, int n_symbols, char* label) {
	int idx;
	// We assume that $gp has 0x10008000
	// TODO: complete here
	idx = find_sym(symbols,n_symbols,label);
	//에러처리 찾는 symbol이 없는 경우
	if (idx == -1) {
		//printf("error1 %s\n", label);
		exit(1);
	}
	//절대주소 연산해서 반환
	//찾은 인덱스 값 - gp베이스 주소 
	return symbols[idx].offset - gp_base_add;
}

/* For beq and bne instructions, used to encode the immediate field 
	 with the given label. */
int pc_offset(struct symbol* symbols, int n_symbols, char* label, int pc) {
	/* TODO: complete here */
	int idx;
	int target;

	idx=find_sym(symbols, n_symbols, label);
	//에러처리 찾는 symbol이 없는 경우
	if (idx == -1) {
		//printf("error2 %s\n", label);
		exit(1);
	}
	
	target = symbols[idx].offset;

	//beq에서는 분기할 symbol의 상대 주소를 줌
	//symbole구조체에 이미 절대주소
	//반환해줘야하는 값은 상대주소
	//*beq는 원래 본인 pc+4에서 출발하도록 설계됨
	//target = pc+4 +imm*4인데 우리는 imm을 구해야하니까 식을 정리하면 
	return (target - (pc + 4)) / 4;
}

/* For J-type instructions, used to encode the immediate field 
	 with the given label. */
int psuedo_offset(struct symbol* symbols, int n_symbols, char* label) {
	/* TODO: complete here */
	int idx;
	int target;

	idx = find_sym(symbols, n_symbols, label);
	//에러처리 찾는 symbol이 없는 경우
	if (idx == -1) {
		//printf("error3 %s\n", label);
		exit(1);
	}

	target = symbols[idx].offset;

	//6bit이 op코드 나머지 26bit이 타겟 주소임
	//실제주소 = target <<2 이니까 실제주소를 26bit에 맞춰야하기때문에 
	return target >> 2;
}

/* A function returns a binary corresponding to the given assembly language. */
unsigned int encode(int pc, char* opcode, char* rs, char* rt, char* rd, char* imm) {
	unsigned int ret = 0U;
	unsigned int f_opcode, f_rs, f_rt, f_rd, f_shamt, f_func, f_imm;
	f_opcode = f_rs = f_rt = f_rd = f_shamt = f_func = f_imm = 0;

	/* TODO: complete here.
		 determine all field values for the given information.
		 we provide a few encoding examples; nop, li, and syscall */

	if (!strcmp(opcode, "nop")) { 
		// 0x00000000
		f_opcode = 0U; f_func = 0U;
	} else if (!strcmp(opcode, "li")) {
		// same as addi $rt, $zero, imm
		f_opcode = 8; f_rt = regnum(rt); f_imm = atoi(rs) & 0xFFFF;
	} else if (!strcmp(opcode, "syscall")) { 
		// 0x0000000C
		f_opcode = 0U; f_func = 12U;
	} 
	
	//R-type
    else if (!strcmp(opcode, "add")) {
        f_opcode = 0U;
        f_rs = regnum(rs);
        f_rt = regnum(rt);
        f_rd = regnum(rd);
        f_shamt = 0U;
        f_func = 0x20U;
    } else if (!strcmp(opcode, "slt")) {
        f_opcode = 0U;
        f_rs = regnum(rs);
        f_rt = regnum(rt);
        f_rd = regnum(rd);
        f_shamt = 0U;
        f_func = 0x2AU;
    } else if (!strcmp(opcode, "nor")) {
        f_opcode = 0U;
        f_rs = regnum(rs);
        f_rt = regnum(rt);
        f_rd = regnum(rd);
        f_shamt = 0U;
        f_func = 0x27U;
    } else if (!strcmp(opcode, "jr")) {
        f_opcode = 0U;
        f_rs = regnum(rs);
        f_rt = 0U;
        f_rd = 0U;
        f_shamt = 0U;
        f_func = 0x08U;
    }

    //I-type
    else if (!strcmp(opcode, "addi")) {
        f_opcode = 0x8U;
        f_rs = regnum(rs);
        f_rt = regnum(rt);
		//정수로 변환해서 하위 16비트만 사용
        f_imm = (unsigned int)(atoi(imm) & 0xFFFF);
    } else if (!strcmp(opcode, "lw")) {
        f_opcode = 0x23U;
        f_rs = regnum(rs);
        f_rt = regnum(rt);
		//lw,sw는 imm이 베이스주소 기준 상대값으로 들어올 수도 있고 label로 들어올 수도 있음
		//label로 들어오면 오프셋 계산으로 사용
        if ((imm[0] >= '0' && imm[0] <= '9') || imm[0] == '-') {
            f_imm = (unsigned int)(atoi(imm) & 0xFFFF);
        } else {
            f_imm = (unsigned int)(gp_offset(dsym, n_dsym, imm) & 0xFFFF);
        }
    } else if (!strcmp(opcode, "sw")) {
        f_opcode = 0x2BU;
        f_rs = regnum(rs);
        f_rt = regnum(rt);

        if ((imm[0] >= '0' && imm[0] <= '9') || imm[0] == '-') {
            f_imm = (unsigned int)(atoi(imm) & 0xFFFF);
        } else {
            f_imm = (unsigned int)(gp_offset(dsym, n_dsym, imm) & 0xFFFF);
        }
    } else if (!strcmp(opcode, "beq")) {
        f_opcode = 0x4U;
        f_rs = regnum(rs);
        f_rt = regnum(rt);

        if ((imm[0] >= '0' && imm[0] <= '9') || imm[0] == '-') {
            f_imm = (unsigned int)(atoi(imm) & 0xFFFF);
        } else {
            f_imm = (unsigned int)(pc_offset(isym, n_isym, imm, pc) & 0xFFFF);
        }
    }

    //J-type
    else if (!strcmp(opcode, "j")) {
        f_opcode = 0x2U;
        f_imm = (unsigned int)(psuedo_offset(isym, n_isym, imm) & 0x03FFFFFF);
    } else if (!strcmp(opcode, "jal")) {
        f_opcode = 0x3U;
        f_imm = (unsigned int)(psuedo_offset(isym, n_isym, imm) & 0x03FFFFFF);
    }

	switch (get_type(opcode)) {
		case R_TYPE:
			return f_opcode << 26 | f_rs << 21 | f_rt << 16 | f_rd << 11
				| f_shamt << 6 | f_func;
		case I_TYPE:
			return f_opcode << 26 | f_rs << 21 | f_rt << 16 | f_imm;
		case J_TYPE:
			return f_opcode << 26 | f_imm;
	}
	return 0;
}

/* This is a utility function to print each file in a machine language. */
void print_fields(unsigned int inst) {
	unsigned int opcode = inst >> 26;
	printf("%3d | ", opcode);
	if (opcode == 2 || opcode == 3) {
		// J-type
		printf("%27d\n", inst & 0x3FFFFFF);
	} else {
		printf("%3d | ", (inst >> 21) & 0x1F );
		printf("%3d | ", (inst >> 16) & 0x1F );
		if (opcode == 0) {
			// R-type
			printf("%3d | ", (inst >> 11) & 0x1F );
			printf("%3d | ", (inst >> 6) & 0x1F );
			printf("%3d\n", (inst) & 0x3F );
		} else {
			// I-type
			printf("%15d\n", (((signed) inst) << 16) >> 16);
		}
	}
}
