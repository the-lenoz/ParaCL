CPMAddPackage(
  NAME googletest
  GITHUB_REPOSITORY google/googletest
  GIT_TAG v1.16.0
  GIT_SHALLOW TRUE
)

target_sources(test_visitor
  PUBLIC
    FILE_SET CXX_MODULES
    FILES
      test_visitor.cppm
)

target_link_libraries(test_visitor PUBLIC parser_lib PRIVATE GTest::gtest)

add_executable(unit_tests driver_test.cpp)
target_link_libraries(unit_tests PRIVATE test_visitor GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(unit_tests)
