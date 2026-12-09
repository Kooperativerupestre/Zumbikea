find_package(SFML 3.1.0 EXACT CONFIG REQUIRED)

add_executable(zumbikea_app
    main.cpp
)

target_link_libraries(zumbikea_app
    PRIVATE
        zumbikea
        SFML::Graphics
)
