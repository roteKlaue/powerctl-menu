cmake_minimum_required(VERSION 3.16)
project(gtk-powerctl-menu C)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

find_package(PkgConfig REQUIRED)
pkg_check_modules(GTK3 REQUIRED gtk+-3.0)

add_executable(powerctl-menu main.c
        conf.c
        conf.h)

target_include_directories(powerctl-menu PRIVATE ${GTK3_INCLUDE_DIRS})
target_link_directories(powerctl-menu PRIVATE ${GTK3_LIBRARY_DIRS})
target_link_libraries(powerctl-menu PRIVATE ${GTK3_LIBRARIES})
target_compile_options(powerctl-menu PRIVATE ${GTK3_CFLAGS_OTHER})

target_compile_options(powerctl-menu PRIVATE
        -Wall
        -Wextra
        -Wpedantic
)
