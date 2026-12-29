add_executable(collections-tests
    hashmap.cpp
)
target_link_libraries(collections-tests
    GTest::gtest_main
    Memory::arena
    Collections::hashmap
)

include(GoogleTest)
gtest_discover_tests(collections-tests)
