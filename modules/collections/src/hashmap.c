#include "collections/hashmap.h"
#include "arena/arena.h"
#include <assert.h>
#include <math.h>

#define T	  Hashmap
#define FNV_BASIS 0xcbf29ce484222325
#define FNV_PRIME 0x100000001b3
#define FIB_64BIT 11400714819323198485ULL
#define BITS	  64

struct KeyPair {
	size_t hash;
	void *value;
};

struct T {
	struct KeyPair *array;
	size_t length;
	size_t r;
};

enum ProbeStatus { PROBE_SUCCESS = 0, PROBE_FAILED };

static size_t
string_hash (char const *key)
{
	char const *ptr = key;
	size_t hash = FNV_BASIS;
	while (*ptr) {
		hash *= FNV_PRIME;
		hash ^= *ptr;
		ptr++;
	}
	return hash;
}

static size_t
fib_mixer (size_t hash, size_t r)
{
	// r = log2(capacity)
	return (hash * FIB_64BIT) >> (BITS - r);
}

/*
 * Probes the system for empty slots after loc
 */
static enum ProbeStatus
linear_probing (struct KeyPair *array, size_t length, size_t hash, size_t loc,
		size_t *res)
{
	size_t i = loc;
	while (i != loc - 1) {
		if (array[i].value == NULL || array[i].hash == hash) {
			*res = i;
			return PROBE_SUCCESS;
		} else if (i == length - 1) {
			i = 0;
		}
		++i;
	}
	return PROBE_FAILED;
}

static enum ProbeStatus
linear_search (struct KeyPair *array, size_t hash, size_t length, size_t loc,
	       void **res)
{
	size_t i = loc;
	while (i != loc - 1) {
		if (array[i].hash == hash) {
			*res = array[i].value;
			return PROBE_SUCCESS;
		} else if (i == length - 1) {
			i = 0;
		}
		++i;
	}
	return PROBE_FAILED;
}

struct T *
Hashmap_create (Arena *arena, size_t length)
{
	struct T *new;
	struct KeyPair *array;
	size_t r;
	assert (length > 0);
	assert (((length & (length - 1)) == 0) && "Capacity is not power of 2");
	r = log2 (length);

	new = (struct T *)Arena_push (arena, sizeof (struct T),
				      alignof (struct T));
	if (new == NULL)
		return NULL;
	array = (struct KeyPair *)Arena_push (
	    arena, length * sizeof (struct KeyPair), alignof (struct KeyPair));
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
Hashmap_set (T *map, char const *key, void *in)
{
	size_t hash = string_hash (key);
	size_t pre_loc = fib_mixer (hash, map->r);
	size_t loc = 0;
	if (linear_probing (map->array, map->length, hash, pre_loc, &loc)
	    != PROBE_SUCCESS)
		return HASH_FULL_MAP;
	map->array[loc] = (struct KeyPair){ .value = in, .hash = hash };
	return HASH_OK;
}

void *
Hashmap_get (T *map, char const *key)
{
	size_t hash = string_hash (key);
	size_t pre_loc = fib_mixer (hash, map->r);
	void *res = NULL;
	if (linear_search (map->array, hash, map->length, pre_loc, &res)
	    != PROBE_SUCCESS)
		return NULL;
	return res;
}

enum HashStatus
Hashmap_pop (T *map, char const *key)
{
	size_t hash = string_hash (key);
	size_t pre_loc = fib_mixer (hash, map->r);
	size_t loc = 0;
	if (linear_probing (map->array, map->length, hash, pre_loc, &loc)
	    != PROBE_SUCCESS)
		return HASH_FAILED;
	map->array[loc] = (struct KeyPair){ .value = NULL, .hash = 0 };
	return HASH_OK;
}
