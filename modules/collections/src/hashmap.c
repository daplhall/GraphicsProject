#include "arena/arena.h"
#include "collections/hashmap.h"
#include <math.h>
#include <assert.h>

#define T Hashmap
#define FNV_BASIS 0xcbf29ce484222325
#define FNV_PRIME 0x100000001b3
#define FIB_64BIT 11400714819323198485ULL
#define BITS 64

struct T {
	char** array;
	size_t length;
	size_t r;
};

static size_t
string_hash(char const *key)
{
	char const *ptr = key;	
	size_t hash = FNV_BASIS;
	while (*ptr){
		hash *= FNV_PRIME;
		hash ^= *ptr;
		ptr ++;
	}
	return hash;
}

static size_t
fib_mixer(size_t hash, size_t r)
{
	// r = log2(capacity)
	return (hash * FIB_64BIT) >> (BITS - r);
}



struct T *
Hashmap_create (Arena *arena, size_t length)
{
	struct T* new ;
	char ** array;
	size_t r;
	assert (length > 0);
	assert (((length & (length - 1)) == 0 ) && "Capacity is not power of 2");
	r = log2(length);
	
	new = (struct T*)Arena_push(arena, sizeof(struct T), alignof(struct T));
	if (new == NULL)
		return NULL;
	array = (char**)Arena_push(arena, length*sizeof(char*), alignof (char *));
	if (array == NULL)
		return NULL;

	*new = (struct T){
		.array = array,
		.length = length,
		.r = r,
	};
	return new;
}


enum HashStatus 
Hashmap_set(T *map, char const* key, void *in)
{
	size_t hash = string_hash(key);
	size_t loc = fib_mixer(hash, map->r);	
	map->array[loc] = (char *)in;
	return HASH_OK;
}

void * 
Hashmap_get(T *map, char const* key)
{
	size_t hash = string_hash(key);
	size_t loc = fib_mixer(hash, map->r);	
	return map->array[loc];
}
