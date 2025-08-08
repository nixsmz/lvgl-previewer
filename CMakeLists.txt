# CMake version
cmake_minimum_required(VERSION 3.15)

# Project
project("LVGL Framework" VERSION 0.0.1 LANGUAGES C CXX)

# Environment variables
set(EXE "preview")

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

# Requirements
find_package(Qt6 REQUIRED COMPONENTS Widgets)

# Source files
file(GLOB_RECURSE SOURCES "src/*.c" "src/*.cpp")

# LVGL configuration
set(LV_BUILD_CONF_PATH "./config/lv_conf.h" CACHE PATH "LVGL configuration file")
set(CONFIG_LV_BUILD_EXAMPLES OFF CACHE PATH "LVGL disable examples")
set(CONFIG_LV_BUILD_DEMOS OFF CACHE PATH "LVGL disable demos")
add_subdirectory("./libs/lvgl")

# Executable
add_executable(${EXE} ${SOURCES} "src/init.rc" "src/resources.qrc")

# Library linking
target_link_libraries(${EXE} PRIVATE lvgl Qt6::Widgets)

# Build options
if(WIN32)
	set_target_properties(${EXE} PROPERTIES WIN32_EXECUTABLE TRUE)
endif()
