#include "collections/hashmap.h"
#include "hashmapfixture.hpp"
#include "gtest/gtest.h"
#include <cstring>
#include <string>

TEST_F (Hashmap256B, Create)
{
	Hashmap *map = Hashmap_create (arena, 4);
	ASSERT_TRUE (map != NULL);
}

TEST_F (Hashmap256B, AssignStr)
{
	Hashmap *map = Hashmap_create (arena, 4);
	ASSERT_TRUE (map != NULL);
	int *ref, *y;
	ref = (int *)Arena_push (arena, sizeof (int), alignof (int));
	std::string key = "Hello";
	enum HashStatus set_status = Hashmap_set (map, key.c_str (), ref);
	y = (int *)Hashmap_get (map, key.c_str ());
	ASSERT_TRUE (set_status == HASH_OK);
	ASSERT_TRUE (ref == y);
	ASSERT_TRUE (*ref == *y);
}

TEST_F (Hashmap256B, FetchStr)
{
	Hashmap *map = Hashmap_create (arena, 4);
	std::string value = "hello world";
	std::string key = "key";

	enum HashStatus status
	    = Hashmap_set (map, key.c_str (), (void *)value.c_str ());
	ASSERT_TRUE (status == HASH_OK);
	char const *res = (char const *)Hashmap_get (map, key.c_str ());
	ASSERT_TRUE (!strcmp (res, value.c_str ()));
}

TEST_F (Hashmap256B, Conflicts)
{
	Hashmap *map = Hashmap_create (arena, 4);
	std::string value1 = "hello";
	std::string value2 = "world";
	std::string key1 = "key1";
	std::string key2 = "key2";
	enum HashStatus status1
	    = Hashmap_set (map, key1.c_str (), (void *)value1.c_str ());
	ASSERT_TRUE (status1 == HASH_OK);
	enum HashStatus status2
	    = Hashmap_set (map, key2.c_str (), (void *)value2.c_str ());
	ASSERT_TRUE (status2 == HASH_OK);
	char const *res1 = (char const *)Hashmap_get (map, key1.c_str ());
	char const *res2 = (char const *)Hashmap_get (map, key2.c_str ());
	ASSERT_TRUE (res1 != NULL);
	ASSERT_TRUE (res2 != NULL);
	ASSERT_TRUE (strcmp (res1, res2));
}

TEST_F (Hashmap256B, OverwriteValue)
{
	Hashmap *map = Hashmap_create (arena, 4);
	std::string value1 = "hello";
	std::string value2 = "world";
	std::string key = "key";
	enum HashStatus status
	    = Hashmap_set (map, key.c_str (), (void *)value1.c_str ());
	ASSERT_TRUE (status == HASH_OK);
	status = Hashmap_set (map, key.c_str (), (void *)value1.c_str ());
	ASSERT_TRUE (status == HASH_OK);
	status = Hashmap_set (map, key.c_str (), (void *)value2.c_str ());
	char const *res = (char const *)Hashmap_get (map, key.c_str ());
	ASSERT_TRUE (!strcmp (res, value2.c_str ()));
}

TEST_F (Hashmap256B, PopElement)
{
	Hashmap *map = Hashmap_create (arena, 4);
	std::string value1 = "hello";
	std::string key = "key";
	enum HashStatus status
	    = Hashmap_set (map, key.c_str (), (void *)value1.c_str ());
	ASSERT_TRUE (status == HASH_OK);
	Hashmap_pop (map, key.c_str ());
	char const *res = (char const *)Hashmap_get (map, key.c_str ());
	ASSERT_TRUE (res == NULL);
};

TEST_F (Hashmap256B, Distribution) { GTEST_SKIP_ ("To be implemented"); }

TEST_F (Hashmap256B, OutOfMemory) { GTEST_SKIP_ ("To be implemented"); }
