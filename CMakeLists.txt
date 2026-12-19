cmake_minimum_required(VERSION 4.5)
project(codepad)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(SDL3 REQUIRED CONFIG)
find_package(glm REQUIRED CONFIG)
find_package(PkgConfig QUIET)

pkg_check_modules(EPOXY IMPORTED_TARGET epoxy)

add_executable(codepad
	src/codepad/App.cpp
   	src/main.cpp
)

target_include_directories(codepad PRIVATE src)
target_link_libraries(codepad PRIVATE
    SDL3::SDL3
    PkgConfig::EPOXY
    glm::glm
)
