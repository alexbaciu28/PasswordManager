cmake_minimum_required(VERSION 3.10)
project(PasswordManager)

set(CMAKE_CXX_STANDARD 17)

find_package(OpenSSL REQUIRED)

add_executable(pm
    main.cpp
    vault.cpp
    crypto.cpp
    storage.cpp
)

target_link_libraries(pm OpenSSL::Crypto)