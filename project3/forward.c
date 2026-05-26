#include "forward.h"

#define ASSERT 1

// BEQ/JR의 ID 단계 forwarding - rs 값 반환 (next_state로 호출)
int forwardIDA(const state_info* state, int valA) {
#ifdef HYU_ITE2031
	unsigned char rs = state->IDEX.RegisterRs; // decode된 BEQ/JR의 rs 번호

	// 2단계 앞 명령어가 rs에 쓰면 forwarding
	if (state->EXMEM.RegWrite == ASSERT && state->EXMEM.RegisterRd != 0
			&& state->EXMEM.RegisterRd == rs)
		return state->EXMEM.ALUResult;

	// 3단계 앞(또는 stall 후) 명령어가 rs에 쓰면 forwarding
	if (state->MEMWB.RegWrite == ASSERT && state->MEMWB.RegisterRd != 0
			&& state->MEMWB.RegisterRd == rs)
		return (state->MEMWB.MemtoReg == ASSERT) ? state->MEMWB.Data : state->MEMWB.ALUResult;

	return valA; // forwarding 불필요: 호출자가 넘긴 레지스터 파일 값 그대로
#endif //HYU_ITE2031
}

// BEQ의 ID 단계 forwarding - rt 값 반환 (forwardIDA와 동일, rt 버전)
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

// EX 단계 명령어의 rs forwarding - 1 or 2 cycle gap 처리
int forwardEXA(const state_info* state) {
#ifdef HYU_ITE2031
	unsigned char rs = state->IDEX.RegisterRs;

	// EX hazard (1-cycle gap): MEM 단계 결과 forwarding
	if (state->EXMEM.RegWrite == ASSERT && state->EXMEM.RegisterRd != 0
			&& state->EXMEM.RegisterRd == rs)
		return state->EXMEM.ALUResult;

	// MEM hazard (2-cycle gap): WB 단계 결과 forwarding (LW면 Data, 아니면 ALUResult)
	if (state->MEMWB.RegWrite == ASSERT && state->MEMWB.RegisterRd != 0
			&& state->MEMWB.RegisterRd == rs)
		return (state->MEMWB.MemtoReg == ASSERT) ? state->MEMWB.Data : state->MEMWB.ALUResult;

	return state->IDEX.valA;
#endif // HYU_ITE2031
}

// EX 단계 명령어의 rt forwarding - forwardEXA와 동일, rt 버전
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

// SW의 MEM 단계 store 데이터 forwarding - WB 단계에서 같은 레지스터 쓰면 forwarding
int forwardMEM(const state_info* state) {
#ifdef HYU_ITE2031
	unsigned char rt = state->EXMEM.RegisterRt; // SW의 store source 레지스터

	if (state->MEMWB.RegWrite == ASSERT && state->MEMWB.RegisterRd != 0
			&& state->MEMWB.RegisterRd == rt)
		return (state->MEMWB.MemtoReg == ASSERT) ? state->MEMWB.Data : state->MEMWB.ALUResult;

	return state->EXMEM.Data; // forwarding 불필요: execute()에서 저장한 값 그대로
#endif //HYU_ITE2031
}
