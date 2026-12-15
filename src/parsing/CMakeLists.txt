file(GLOB sources "*.cpp")
add_library(parsing OBJECT ${sources})
target_include_directories(parsing PUBLIC ${CMAKE_SOURCE_DIR}/include)
