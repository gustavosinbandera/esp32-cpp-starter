cmake_minimum_required(VERSION 3.16)

# Exportar compile_commands.json para autocompletado C/C++ (clangd / Neovim / VS Code)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(esp32_cpp_starter)
