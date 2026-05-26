#include "forward.h"

#define ASSERT 1

// ID forwarding: BEQ/JR의 rs (next_state로 호출)
int forwardIDA(const state_info* state, int valA) {
#ifdef HYU_ITE2031
	unsigned char rs = state->IDEX.RegisterRs;

	// EX 단계에서 쓰면 forwarding
	if (state->EXMEM.RegWrite == ASSERT && state->EXMEM.RegisterRd != 0
			&& state->EXMEM.RegisterRd == rs)
		return state->EXMEM.ALUResult;

	// MEM 단계에서 쓰면 forwarding (lw면 Data, 아니면 ALUResult)
	if (state->MEMWB.RegWrite == ASSERT && state->MEMWB.RegisterRd != 0
			&& state->MEMWB.RegisterRd == rs)
		return (state->MEMWB.MemtoReg == ASSERT) ? state->MEMWB.Data : state->MEMWB.ALUResult;

	return valA; // forwarding 불필요
#endif //HYU_ITE2031
}

// ID forwarding: BEQ의 rt
int forwardIDB(const state_info* state, int valB) {
#ifdef HYU_ITE2031
	unsigned char rt = state->IDEX.RegisterRt;

	if (state->EXMEM.RegWrite == ASSERT && state->EXMEM.RegisterRd != 0
			&& state->EXMEM.RegisterRd == rt)
		return state->EXMEM.ALUResult;

	if (state->MEMWB.RegWrite == ASSERT && state->MEMWB.RegisterRd != 0
			&& state->MEMWB.RegisterRd == rt)
		return (state->MEMWB.MemtoReg == ASSERT) ? state->MEMWB.Data : state->MEMWB.ALUResult;

	return valB;
#endif // HYU_ITE2031
}

// EX forwarding: rs
int forwardEXA(const state_info* state) {
#ifdef HYU_ITE2031
	unsigned char rs = state->IDEX.RegisterRs;

	// EX hazard (1-cycle gap)
	if (state->EXMEM.RegWrite == ASSERT && state->EXMEM.RegisterRd != 0
			&& state->EXMEM.RegisterRd == rs)
		return state->EXMEM.ALUResult;

	// MEM hazard (2-cycle gap)
	if (state->MEMWB.RegWrite == ASSERT && state->MEMWB.RegisterRd != 0
			&& state->MEMWB.RegisterRd == rs)
		return (state->MEMWB.MemtoReg == ASSERT) ? state->MEMWB.Data : state->MEMWB.ALUResult;

	return state->IDEX.valA;
#endif // HYU_ITE2031
}

// EX forwarding: rt
int forwardEXB(const state_info* state) {
#ifdef HYU_ITE2031
	unsigned char rt = state->IDEX.RegisterRt;

	if (state->EXMEM.RegWrite == ASSERT && state->EXMEM.RegisterRd != 0
			&& state->EXMEM.RegisterRd == rt)
		return state->EXMEM.ALUResult;

	if (state->MEMWB.RegWrite == ASSERT && state->MEMWB.RegisterRd != 0
			&& state->MEMWB.RegisterRd == rt)
		return (state->MEMWB.MemtoReg == ASSERT) ? state->MEMWB.Data : state->MEMWB.ALUResult;

	return state->IDEX.valB;
#endif // HYU_ITE2031
}

// MEM forwarding: SW store 데이터
int forwardMEM(const state_info* state) {
#ifdef HYU_ITE2031
	unsigned char rt = state->EXMEM.RegisterRt;

	if (state->MEMWB.RegWrite == ASSERT && state->MEMWB.RegisterRd != 0
			&& state->MEMWB.RegisterRd == rt)
		return (state->MEMWB.MemtoReg == ASSERT) ? state->MEMWB.Data : state->MEMWB.ALUResult;

	return state->EXMEM.Data;
#endif //HYU_ITE2031
}
