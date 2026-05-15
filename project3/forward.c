#include "forward.h"

int forwardIDA(const state_info* state, int valA) {
#ifdef HYU_ITE2031
	// TODO: complete here
	// No forwording
	return valA;
#endif //HYU_ITE2031
}

int forwardIDB(const state_info* state, int valB) {
#ifdef HYU_ITE2031
	// TODO: complete here
	// No forwording
	return valB;
#endif // HYU_ITE2031
}

int forwardEXA(const state_info* state) {
#ifdef HYU_ITE2031
	// TODO: complete here
	// No forwording
	return state->IDEX.valA;
#endif // HYU_ITE2031
}

int forwardEXB(const state_info* state) {
#ifdef HYU_ITE2031
	// TODO: complete here
	// No forwording
	return state->IDEX.valB;
#endif // HYU_ITE2031
}

int forwardMEM(const state_info* state) {
#ifdef HYU_ITE2031
	// TODO: complete here
	// No forwording
	return state->EXMEM.Data;
#endif //HYU_ITE2031
}
