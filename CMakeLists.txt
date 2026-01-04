cmake_minimum_required(VERSION 3.21)
project(dl_x_gecko_core LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(DLX_USE_LIBXUL "Enable Gecko libxul embedding" OFF)

add_subdirectory(core)
add_subdirectory(storage)
add_subdirectory(ui)

