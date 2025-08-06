cmake_minimum_required(VERSION 3.5)

project(genetic_guide LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(genetic_guide main.cpp)

include(GNUInstallDirs)
install(TARGETS genetic_guide
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
