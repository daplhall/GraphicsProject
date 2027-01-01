#ifndef GUARD_COLLECTIONS_HASHMAP_H
#define GUARD_COLLECTIONS_HASHMAP_H

#ifdef __cplusplus
extern "C" {
#endif

#include "arena/arena.h"
#include <stdint.h>

#define Hashmap T
typedef struct T T;

enum HashStatus {
	HASH_OK = 0,
	HASH_FULL_MAP,
	HASH_FAILED,
};

T *Hashmap_create (Arena *arena, uint64_t length);
enum HashStatus Hashmap_set (T *map, char const *key, void *in);
void *Hashmap_get (T *map, char const *key);
enum HashStatus Hashmap_pop (T *map, char const *key);

#ifdef __cplusplus
}
#endif
#endif // GUARD_COLLECTIONS_HASHMAP_H
