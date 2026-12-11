add_subdirectory(tables)
add_executable(kvdb main.cpp)
target_include_directories(kvdb PRIVATE ../include)
