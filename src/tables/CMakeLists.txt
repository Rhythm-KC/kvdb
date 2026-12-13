file(GLOB sources "*.cpp")
add_library(tables OBJECT ${sources})
target_include_directories(tables PUBLIC ${CMAKE_SOURCE_DIR}/include)
