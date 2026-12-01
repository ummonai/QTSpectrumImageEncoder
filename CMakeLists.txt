cmake_minimum_required(VERSION 3.25)

project(QTSpectrumImageEncoder VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets)
qt_standard_project_setup()

qt_add_executable(QTSpectrumImageEncoder
    src/main.cpp
    src/MainWindow.cpp
    src/MainWindow.h
)

target_link_libraries(QTSpectrumImageEncoder PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets)

set_target_properties(QTSpectrumImageEncoder PROPERTIES
    WIN32_EXECUTABLE ON
    VS_DEBUGGER_WORKING_DIRECTORY "$<TARGET_FILE_DIR:QTSpectrumImageEncoder>"
)

set_property(DIRECTORY PROPERTY VS_STARTUP_PROJECT QTSpectrumImageEncoder)
