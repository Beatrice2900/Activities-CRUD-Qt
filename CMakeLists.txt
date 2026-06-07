cmake_minimum_required(VERSION 3.20)
project(lab6)

set(CMAKE_CXX_STANDARD 20)

set(CMAKE_PREFIX_PATH "/opt/homebrew/opt/qt@6")

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 COMPONENTS Widgets REQUIRED)

add_executable(lab6
        main.cpp
        domain.cpp
        domain.h
        repository.cpp
        repository.h
        service.cpp
        service.h
        tests.cpp
        tests.h
        validator.cpp
        validator.h
        GUI.h
        GUI.cpp
        CosGUI.h
        CosGUI.cpp
        Observer.h
        CosCRUDGUI.cpp
        CosCRUDGUI.h
        CosReadOnlyGui.cpp
        CosReadOnlyGui.h
        TabelModel.h
        TabelModel.cpp)

target_link_libraries(lab6 PRIVATE Qt6::Widgets)