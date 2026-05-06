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
	}

	// Decode the given instruction
	setup_fields(inst, &fields);

	// Read registers and store them into pipeline registers
	reg_file_read(fields.rs, fields.rt, IDEX);

	// Store pipeline registers
	// TODO: complete here 

	// Determine control signals
	setup_control(inst, &ctl);
	
	// Store control into pipeline registers
	// TODO: complete here 
#endif //HYU_ITE2031
} 

void execute(const IDEX_reg* IDEX, const int valA, const int valB, 
		EXMEM_reg* EXMEM) {
	int ALU_ctl, ALU_out;
#ifdef HYU_ITE2031
	// TODO: complete here 
	// ALU_ctl = setup_ALU_ctl(...);
	// ALU_out = do_ALU(...);

	// Store pipeline registers

	// Store control into pipeline registers
#endif //HYU_ITE2031
}

void memory(const EXMEM_reg* EXMEM, const int valB, MEMWB_reg* MEMWB) {
#ifdef HYU_ITE2031
	// TODO: complete here 
	// Data access

	// Store pipeline registers

	// Store control into pipeline registers
#endif //HYU_ITE2031
}

void writeback(const MEMWB_reg* MEMWB, IDEX_reg* IDEX,
		retirement_info* retired) {
#ifdef HYU_ITE2031
	// TODO: complete here 

#endif //HYU_ITE2031
	// fill the retirement information which is used in print_state()
	retired->PC = MEMWB->PC;
	retired->Inst = MEMWB->Inst;
}
