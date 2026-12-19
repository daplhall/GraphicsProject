#include <string>
#include "hashmapfixture.hpp"
#include "collections/hashmap.h"
#include "gtest/gtest.h"

TEST_F (Hashmap256B, Create)
{
	Hashmap *map = Hashmap_create (arena, 4);
	ASSERT_TRUE (map != NULL);
}

TEST_F (Hashmap256B, AssignStr) { 
	Hashmap *map = Hashmap_create(arena, 4);
	ASSERT_TRUE (map != NULL);
	int *ref, *y;
	ref = (int *) Arena_push(arena, sizeof(int), alignof(int));
	std::string key = "Hello";
	enum HashStatus set_status = Hashmap_set(map, key.c_str(), ref);
	y = (int *)Hashmap_get(map, key.c_str());
	ASSERT_TRUE(set_status == HASH_OK);
	ASSERT_TRUE(ref == y);
	ASSERT_TRUE(*ref == *y);
}
enum HashStatus Hashmap_set(T *map, char *key, void *in);
void* Hashmap_get(T *map, char* key);

TEST_F (Hashmap256B, FetchStr) { GTEST_SKIP_ ("To be implemented"); }

TEST_F (Hashmap256B, Distribution) { GTEST_SKIP_ ("To be implemented"); }

TEST_F (Hashmap256B, PopElement) { GTEST_SKIP_ ("To be implemented"); };

TEST_F (Hashmap256B, OverwriteValue) { GTEST_SKIP_ ("To be implemented"); }

TEST_F (Hashmap256B, OutOfMemory) { GTEST_SKIP_ ("To be implemented"); }
