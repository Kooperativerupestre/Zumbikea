find_package(GTest 1.18.0 EXACT CONFIG REQUIRED)

add_executable(zumbikea_tests
    library_tests.cpp
)

target_link_libraries(zumbikea_tests
    PRIVATE
        zumbikea
        GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(zumbikea_tests)
