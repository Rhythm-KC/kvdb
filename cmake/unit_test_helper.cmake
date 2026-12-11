function(build_gtest test_name test_sources lib_to_test)
    set(cpp_src "")
    foreach(name ${test_sources})
        string(REPLACE "_test" "" cpp_src_name "${name}")
        list(APPEND cpp_src ${cpp_src_name})
    endforeach()

    add_executable(${test_name} ${test_sources})
    target_link_libraries(${test_name} PRIVATE ${lib_to_test}
                          GTest::gtest_main GTest::gmock)

    gtest_discover_tests(${test_name} PROPERTIES LABELS ${test_name})
endfunction()
