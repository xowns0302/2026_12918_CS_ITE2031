#include "pipeline.h"

#include "simulator.h"
#include "alu.h"
#include "control.h"
#include "reg_file.h"
#include "mem.h"
#include "forward.h"

#include <string.h>

void fetch(const unsigned int pc, IFID_reg* IFID) {
	unsigned int inst = inst_fetch(pc);
	IFID->PC = pc + 4;
	IFID->Inst = inst_fetch(pc);
}

void decode(const IFID_reg* IFID, const int detected, IDEX_reg* IDEX) {
	unsigned int inst;
	field_info fields;
	control ctl;
	inst = IFID->Inst;
#ifdef HYU_ITE2031
	// Detect any pipeline hazard and stall
	// TODO: complete here 
	if (detected) {
		// NOP 버블 삽입: PC는 IFID->PC 유지, 제어신호는 NOP(DONT_CARE) 값으로
		control nop_ctl;
		setup_control(NOP_INSTR, &nop_ctl);
		memset(IDEX, 0, sizeof(IDEX_reg));
		IDEX->PC       = IFID->PC;
		IDEX->ALUOp    = nop_ctl.ALUOp;
		IDEX->RegDest  = nop_ctl.RegDest;
		IDEX->MemRead  = nop_ctl.MemRead;
		IDEX->MemtoReg = nop_ctl.MemtoReg;
		IDEX->MemWrite = nop_ctl.MemWrite;
		IDEX->ALUSrc   = nop_ctl.ALUSrc;
		IDEX->RegWrite = nop_ctl.RegWrite;
		PCWrite   = 0;
		IFIDWrite = 0;
		return;
	}

	// Decode the given instruction
	setup_fields(inst, &fields);

	// Read registers and store them into pipeline registers
	reg_file_read(fields.rs, fields.rt, IDEX);

	// Store pipeline registers
	// TODO: complete here 
	//기계어 decode 후 해당 레지스터 필드 가져와서 세팅 해주고 idex 파이프라인 레지스터에 저장
	IDEX->PC          = IFID->PC;
	IDEX->Inst        = inst;
	IDEX->OPCode      = fields.opcode;
	IDEX->RegisterRs  = fields.rs;
	IDEX->RegisterRt  = fields.rt;
	IDEX->RegisterRd  = fields.rd;
	IDEX->Imm         = fields.imm;

	// Determine control signals
	setup_control(inst, &ctl);
	
	// Store control into pipeline registers
	// TODO: complete here 
	// Jump, Branch는 IDEX에 없음 → update_state()에서 inst로 직접 판단
	IDEX->ALUOp    = ctl.ALUOp;
	IDEX->RegDest  = ctl.RegDest;
	IDEX->MemRead  = ctl.MemRead;
	IDEX->MemtoReg = ctl.MemtoReg;
	IDEX->MemWrite = ctl.MemWrite;
	IDEX->ALUSrc   = ctl.ALUSrc;
	IDEX->RegWrite = ctl.RegWrite;
#endif //HYU_ITE2031
} 

void execute(const IDEX_reg* IDEX, const int valA, const int valB, 
		EXMEM_reg* EXMEM) {
	int ALU_ctl, ALU_out;
#ifdef HYU_ITE2031
	// TODO: complete here 
	// ALU_ctl = setup_ALU_ctl(...);
	// ALU_out = do_ALU(...);
	
	// ALU 입력B 결정: ALUSrc=1이면 imm, 0이면 레지스터 valB
	int alu_inputB = (IDEX->ALUSrc == ASSERT) ? IDEX->Imm : valB;

	// ALU 연산
	ALU_ctl = setup_ALU_ctl(IDEX->ALUOp, IDEX->OPCode, IDEX->Inst & 0x3F);// 어떤 연산이 필요한지 체크
	ALU_out = do_ALU(valA, alu_inputB, ALU_ctl);// 연산 후 리턴

	// Store pipeline registers
	EXMEM->PC         = IDEX->PC;
	EXMEM->Inst       = IDEX->Inst;
	EXMEM->RegisterRt = IDEX->RegisterRt;  // SW 포워딩 때 필요
	// RegDest=1 rd / RegDest=0 rt 미리 MEMWB에 RegisterRt 필드 없어서 여기서 결정
	EXMEM->RegisterRd = (IDEX->RegDest == ASSERT) ? IDEX->RegisterRd : IDEX->RegisterRt;
	EXMEM->ALUResult  = ALU_out;
	EXMEM->Data       = valB;  // SW의 저장할 데이터 (MEM 단계에서 forwardMEM으로 교정)

	// Store control into pipeline registers
	EXMEM->RegDest  = IDEX->RegDest;
	EXMEM->MemRead  = IDEX->MemRead;
	EXMEM->MemtoReg = IDEX->MemtoReg;
	EXMEM->MemWrite = IDEX->MemWrite;
	EXMEM->RegWrite = IDEX->RegWrite;
#endif //HYU_ITE2031
}

void memory(const EXMEM_reg* EXMEM, const int valB, MEMWB_reg* MEMWB) {
#ifdef HYU_ITE2031
	// TODO: complete here 
	// Data access
	if (EXMEM->MemWrite == ASSERT) // 데이터를 메모리에 써야하는 경우
		data_store(EXMEM->ALUResult, valB);

	MEMWB->Data = (EXMEM->MemRead == ASSERT) ? data_load(EXMEM->ALUResult) : 0; 
	//lw인 경우 데이터를 읽어서 memwb 레지스터로 데이터 넣어주기

	// Store pipeline registers
	MEMWB->PC         = EXMEM->PC;
	MEMWB->Inst       = EXMEM->Inst;
	MEMWB->RegisterRd = EXMEM->RegisterRd;
	MEMWB->ALUResult  = EXMEM->ALUResult;

	// Store control into pipeline registers
	MEMWB->RegDest  = EXMEM->RegDest;
	MEMWB->MemtoReg = EXMEM->MemtoReg;
	MEMWB->RegWrite = EXMEM->RegWrite;
#endif //HYU_ITE2031
}

void writeback(const MEMWB_reg* MEMWB, IDEX_reg* IDEX,
		retirement_info* retired) {
#ifdef HYU_ITE2031
	// TODO: complete here 

	if (MEMWB->RegWrite == ASSERT) {// 
		unsigned int write_data = (MEMWB->MemtoReg == ASSERT) ? MEMWB->Data : MEMWB->ALUResult;
		// memtoreg가 1이면 데이터 읽어온거 레지스터에 저장, 0이면 alu 계산 결과 를 레지스터에 갖다 쓰기
		reg_file_write(MEMWB->RegisterRd, write_data, IDEX);
	}
#endif //HYU_ITE2031
	// fill the retirement information which is used in print_state()
	retired->PC = MEMWB->PC;
	retired->Inst = MEMWB->Inst;
}
