cmake_minimum_required(VERSION 4.3)
project(work_toolbox)

set(CMAKE_CXX_STANDARD 17)

add_executable(work_toolbox main.cpp
        LogManager/LogManager.cpp
        )

target_compile_options(work_toolbox PRIVATE
        -ffile-prefix-map=${CMAKE_SOURCE_DIR}/=
        -fmacro-prefix-map=${CMAKE_SOURCE_DIR}/=
)

target_include_directories(work_toolbox PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/LogManager
)


