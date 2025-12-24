cmake_minimum_required(VERSION 3.31)
project(AppointmentSchedulingSoftware)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOMOC ON)

# Tell CMake where to find Qt6
set(CMAKE_PREFIX_PATH "/usr/lib/x86_64-linux-gnu/cmake")

find_package(Qt6 REQUIRED COMPONENTS Widgets Sql)

add_executable(AppointmentSchedulingSoftware
                main.cpp
                MainAppWindow.h)

target_link_libraries(AppointmentSchedulingSoftware Qt6::Widgets Qt::Sql)