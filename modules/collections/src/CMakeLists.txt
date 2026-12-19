add_library(hashmap
	hashmap.c
)

add_library(Collections::hashmap ALIAS hashmap)

target_include_directories(hashmap
	PUBLIC
	${CMAKE_CURRENT_SOURCE_DIR}/../include
	PRIVATE
	./.
)

target_link_libraries(hashmap
	PRIVATE
	Memory::arena
	Fundamentals::core
	Options::compile
	Options::link
)


