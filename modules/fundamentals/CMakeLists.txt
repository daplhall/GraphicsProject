add_library(fundamentals INTERFACE)

add_library(Fundamentals::core ALIAS fundamentals)

target_include_directories(fundamentals
	INTERFACE
	${CMAKE_CURRENT_SOURCE_DIR}/include
)

