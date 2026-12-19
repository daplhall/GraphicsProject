#include <string>
#include "hashmapfixture.hpp"
#include "gtest/gtest.h"

TEST_F (Hashmap256B, Create)
{
	Hashmap *map = Hashmap_create (arena);
	ASSERT_TRUE (map != NULL);
}
/*
TEST_F (Hashmap256B, AssignStr) { 
	Hashmap *map = Hashmap_create(arena);
	int ref = 4, y;
	std::string key = "Hello";
	enum HashStatus set_status = Hashmap_set(map, key, (void *)&ref);
	enum HashStatus get_status = Hashmap_get(map, key, &y);
	ASSERT_TRUE(get_status == HASH_OK);
	ASSERT_TRUE(ref == y);
}
*/

TEST_F (Hashmap256B, FetchStr) { GTEST_SKIP_ ("To be implemented"); }

TEST_F (Hashmap256B, Distribution) { GTEST_SKIP_ ("To be implemented"); }

TEST_F (Hashmap256B, PopElement) { GTEST_SKIP_ ("To be implemented"); };

TEST_F (Hashmap256B, OverwriteValue) { GTEST_SKIP_ ("To be implemented"); }

TEST_F (Hashmap256B, OutOfMemory) { GTEST_SKIP_ ("To be implemented"); }
