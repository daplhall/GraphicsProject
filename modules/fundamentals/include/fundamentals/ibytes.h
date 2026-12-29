#ifndef GUARD_FUNDAMENTALS_IBYTES_H
#define GUARD_FUNDAMENTALS_IBYTES_H
#ifdef __cplusplus
extern "C" {
#endif

#define KiB(x) ((uint64_t)(x) * 1024ULL)
#define MiB(x) ((uint64_t)(x) * 1048576ULL)
#define GiB(x) ((uint64_t)(x) * 1073741824ULL)
#define TiB(x) ((uint64_t)(x) * 1099511627776ULL)

#ifdef __cplusplus
}
#endif
#endif //GUARD_FUNDAMENTALS_IBYTES_H
