#include "hazard.h"
#include "control.h"

int detect_load_use_data_hazard(const state_info* state) {
#ifdef HYU_ITE2031
	// TODO: complete here
	if (state->IDEX.MemRead == ASSERT) { // memread가 assert면 lw이기 때문에 lw가 idex에 있을 때 
		unsigned char rs = (state->IFID.Inst >> 21) & 0x1F; // ifid 의 rs, rt의 레지스터 번호를 가져와서
		unsigned char rt = (state->IFID.Inst >> 16) & 0x1F;
		if (state->IDEX.RegisterRt != 0 && 
				(state->IDEX.RegisterRt == rs || state->IDEX.RegisterRt == rt))
				// lw에서 사용하는 레지스터를 ifid에서 사용하고 있는지를 체크 한 후 있으면 1을 반환
			return 1;
	}
	return 0;
#endif //HYU_ITE2031
}

int detect_data_hazard_for_branch(const state_info* state) {
#ifdef HYU_ITE2031
	// TODO: complete here
	//beq, jr은 id 단계에서 레지스터 값이 필요함
	//바로 직전 load 명령어가 있을경우 2 stall이 필요하고
	//2개전에 lw명령어가 있거나 바로 직전에 alu 계산 결과가 필요한 경우
	int inst_type = get_inst_type(state->IFID.Inst);
	if (inst_type != BEQ && inst_type != JR)
		return 0;

	unsigned char rs = (state->IFID.Inst >> 21) & 0x1F;
	unsigned char rt = (state->IFID.Inst >> 16) & 0x1F;

	// IDEX 단계 명령어는 아직 결과 없음 → stall
	unsigned char idex_dest = (state->IDEX.RegDest == ASSERT)
		? state->IDEX.RegisterRd : state->IDEX.RegisterRt;
		// regdest가 r타입이면 rd i타입이면 rt 레지스터 번호를 가져온다
	if (state->IDEX.RegWrite == ASSERT && idex_dest != 0) {
		//regwrite이 1이면 beq직전에 alu연산이나 lw가 수행된 것이므로 스톨을 1 걸어줌
		if (idex_dest == rs || (inst_type == BEQ && idex_dest == rt))
			return 1;
	}

	// EXMEM 단계 LW는 메모리 읽기 아직 안 끝남 → stall
	if (state->EXMEM.MemRead == ASSERT && state->EXMEM.RegisterRd != 0) {
		//memread가 1이면 lw니까 한 번 더 여기서 lw stall을 걸어준다
		if (state->EXMEM.RegisterRd == rs ||
				(inst_type == BEQ && state->EXMEM.RegisterRd == rt))
			return 1;
	}

	return 0;
#endif //HYU_ITE2031
}
