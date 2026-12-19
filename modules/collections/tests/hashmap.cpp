#include <string>
#include "hashmapfixture.hpp"
#include "collections/hashmap.h"
#include "gtest/gtest.h"
#include <cstring>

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

TEST_F (Hashmap256B, FetchStr) { 
	Hashmap *map = Hashmap_create(arena, 4);
	std::string value = "hello world";
	std::string key = "key";

	enum HashStatus status = Hashmap_set(map, key.c_str(),(void *)value.c_str());
	ASSERT_TRUE(status == HASH_OK);
	char const *res = (char const*)Hashmap_get(map, key.c_str());
	ASSERT_TRUE(!strcmp(res, value.c_str()));
}

TEST_F (Hashmap256B, Distribution) { GTEST_SKIP_ ("To be implemented"); }

TEST_F (Hashmap256B, PopElement) { GTEST_SKIP_ ("To be implemented"); };

TEST_F (Hashmap256B, OverwriteValue) { GTEST_SKIP_ ("To be implemented"); }

TEST_F (Hashmap256B, OutOfMemory) { GTEST_SKIP_ ("To be implemented"); }
