#ifndef GUARD_COLLECTIONS_HASHMAP_H
#define GUARD_COLLECTIONS_HASHMAP_H

#ifdef __cplusplus
extern "C" {
#endif

#include "arena/arena.h"

#define Hashmap T
typedef struct T T;

enum HashStatus {
	HASH_OK = 0,
	HASH_FULL_MAP,
};

T *Hashmap_create (Arena *arena);
enum HashStatus Hashmap_set(T *map, char *key, void *in);
enum HashStatus Hashmap_get(T *map, char* key, void *out);
#ifdef __cplusplus
}
#endif
#endif // GUARD_COLLECTIONS_HASHMAP_H
