add_library(tables OBJECT hash_mapped_table.cpp)
target_include_directories(tables PUBLIC ${CMAKE_SOURCE_DIR}/include)
