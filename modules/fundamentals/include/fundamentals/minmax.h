#ifndef GUARD_FUNDAMENTALS_MINMAX_H
#define GUARD_FUNDAMENTALS_MINMAX_H
#ifdef __cplusplus
extern "C" {
#endif

#if defined(__GNUC__) || defined(__clang__) || defined(BASE_CONTAINER_OF)
#define max(a, b)                        \
	__extension__ ({                 \
		__typeof__ (a) _a = (a); \
		__typeof__ (b) _b = (b); \
		_a > _b ? _a : _b;       \
	})
#else
#define max(a, b) (_a) > (_b) ? (_a) : (_b)
#endif

#ifdef __cplusplus
}
#endif
#endif //GUARD_FUNDAMENTALS_MINMAX_H
