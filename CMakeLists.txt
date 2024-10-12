project(Threads C CXX)

cmake_minimum_required(VERSION 3.22)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED True)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

file(GLOB CLIENT client_src/*.cpp)
file(GLOB SERVER server_src/*.cpp)
file(GLOB COMMON common_src/*.cpp)

add_definitions(-DDEBUG -Dwrapsocks=1)
add_compile_options(-Wall -Werror -pedantic -pedantic-errors -O0 -ggdb -fno-inline -D _POSIX_C_SOURCE=200809L)
add_link_options(-lm -pthread -Wl,--wrap=send -Wl,--wrap=recv)

add_executable(Client ${CLIENT} ${COMMON})
add_custom_command(
        TARGET Client
        PRE_LINK
        COMMAND pre-commit run --all-files
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})

add_executable(Server ${SERVER} ${COMMON})
add_custom_command(
        TARGET Server
        PRE_LINK
        COMMAND pre-commit run --all-files
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})

add_custom_target(Test
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}

        COMMAND make clean -f MakefileThreads
        COMMAND make -f MakefileThreads wrapsocks=1
        COMMAND ./run_tests.sh ./ ./casos multi-client valgrind
        COMMAND make clean -f MakefileThreads
        COMMAND ./compare_outputs.sh ./casos ./salidas)

add_custom_target(Clean
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
        COMMAND make clean -f MakefileThreads)