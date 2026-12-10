add_library(zumbikea STATIC
    main.cpp
)

target_include_directories(zumbikea
    PUBLIC
        "${PROJECT_SOURCE_DIR}"
        "${CMAKE_CURRENT_SOURCE_DIR}"
)

target_compile_features(zumbikea PUBLIC cxx_std_20)
