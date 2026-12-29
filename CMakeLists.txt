cmake_minimum_required(VERSION 3.16)
project(DesktopPet LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(desktop-pet
    src/main.cpp
    src/pet.h
    src/pet.cpp
)

target_link_libraries(desktop-pet PRIVATE Qt6::Widgets)

# macOS: 产出标准 .app 包（其他平台自动忽略此属性）
set_target_properties(desktop-pet PROPERTIES MACOSX_BUNDLE TRUE)
