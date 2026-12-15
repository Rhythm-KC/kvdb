FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
  SYSTEM
)

FetchContent_MakeAvailable(googletest)
include(GoogleTest)
list(APPEND CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/cmake")
include(unit_test_helper)

enable_testing()
add_subdirectory(tables)
add_subdirectory(parsing)
