find_package(GTest 1.18.0 EXACT CONFIG REQUIRED)

file(GLOB_RECURSE ZUMBIKEA_TEST_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
)

add_executable(zumbikea_tests ${ZUMBIKEA_TEST_SOURCES})

target_link_libraries(zumbikea_tests
    PRIVATE
        zumbikea
        GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(zumbikea_tests)
