cmake_minimum_required(VERSION 3.28)

project(Zumbikea VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)

option(ZUMBIKEA_BUILD_APP "Build the SFML application" ON)
option(ZUMBIKEA_BUILD_TESTS "Build the GoogleTest test suite" ON)
set(ZUMBIKEA_SANITIZER "" CACHE STRING "Sanitizer to enable: address or thread")
set_property(CACHE ZUMBIKEA_SANITIZER PROPERTY STRINGS "" address thread)

if (NOT ZUMBIKEA_SANITIZER STREQUAL "")
    if (NOT CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang|AppleClang")
        message(FATAL_ERROR "ZUMBIKEA_SANITIZER requires GCC or Clang")
    endif ()

    if (ZUMBIKEA_SANITIZER STREQUAL "address")
        set(_zumbikea_sanitizer_flags -fsanitize=address,undefined)
    elseif (ZUMBIKEA_SANITIZER STREQUAL "thread")
        set(_zumbikea_sanitizer_flags -fsanitize=thread)
    else ()
        message(FATAL_ERROR "ZUMBIKEA_SANITIZER must be empty, 'address' or 'thread'")
    endif ()

    add_compile_options(${_zumbikea_sanitizer_flags} -fno-omit-frame-pointer)
    add_link_options(${_zumbikea_sanitizer_flags})
endif ()

file(GLOB_RECURSE ZUMBIKEA_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_SOURCE_DIR}/zumbikea/*.cpp"
)
list(REMOVE_ITEM ZUMBIKEA_SOURCES "${CMAKE_SOURCE_DIR}/zumbikea/main.cpp")

add_library(zumbikea STATIC)

target_sources(zumbikea
    PRIVATE
        ${ZUMBIKEA_SOURCES}
)

target_include_directories(zumbikea
    PUBLIC
        "${CMAKE_SOURCE_DIR}"
)

target_compile_features(zumbikea PUBLIC cxx_std_23)

if (ZUMBIKEA_BUILD_APP)
    find_package(SFML 3.1.0 EXACT CONFIG REQUIRED)

    file(GLOB_RECURSE ZUMBIKEA_APP_SOURCES CONFIGURE_DEPENDS
        "${CMAKE_SOURCE_DIR}/app/*.cpp"
    )

    add_executable(zumbikea_app ${ZUMBIKEA_APP_SOURCES})
    target_link_libraries(zumbikea_app
        PRIVATE
            zumbikea
            SFML::Graphics
    )
endif ()

if (ZUMBIKEA_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif ()
