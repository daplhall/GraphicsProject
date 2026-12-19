#ifndef GUARD_ALIGNMENT_ALIGN_POW2_H
#define GUARD_ALIGNMENT_ALIGN_POW2_H
#ifdef __cplusplus
extern "C" {
#endif
#include <stdint.h>
#include <assert.h>
uint64_t align_pow2(uint64_t v){
	assert (v > 0);
	v--;
	v |= v >> 1;
	v |= v >> 2;
	v |= v >> 4;
	v |= v >> 8;
	v |= v >> 16;
	v |= v >> 32;
	return ++v;
}
#ifdef __cplusplus
}
#endif
#endif //GUARD_ALIGNMENT_ALIGN_POW2_H
