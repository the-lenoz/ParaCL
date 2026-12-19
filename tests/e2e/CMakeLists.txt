find_package(Pytest REQUIRED)

pytest_discover_tests(
    paracl_e2e
    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
    DEPENDS paracl
    # test file list??
    DISCOVERY_EXTRA_ARGS "--interpreter-bin=$<TARGET_FILE:paracl>"
    EXTRA_ARGS "--interpreter-bin=$<TARGET_FILE:paracl>"
)
