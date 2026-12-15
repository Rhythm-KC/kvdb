add_subdirectory(tables)
add_subdirectory(parsing)
add_executable(kvdb main.cpp)
target_include_directories(kvdb PRIVATE ${CMAKE_SOURCE_DIR}/include)
