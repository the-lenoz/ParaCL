CPMAddPackage(
  NAME googletest
  GITHUB_REPOSITORY google/googletest
  GIT_TAG v1.16.0
  GIT_SHALLOW TRUE
)

add_executable(unit_tests driver_test.cpp)

target_sources(unit_tests
  PUBLIC
    FILE_SET CXX_MODULES
    FILES
      test_visitor.cppm
)

target_link_libraries(unit_tests PUBLIC parser_lib PRIVATE GTest::gtest)

target_link_libraries(unit_tests PRIVATE test_visitor GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(unit_tests)
