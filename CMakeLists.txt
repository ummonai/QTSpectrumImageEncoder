cmake_minimum_required(VERSION 3.25)

project(QTSpectrumImageEncoder VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Multimedia)
qt_standard_project_setup()

qt_add_executable(QTSpectrumImageEncoder
    src/main.cpp
    src/AudioPlayer.cpp
    src/AudioPlayer.h
    src/MainWindow.cpp
    src/MainWindow.h
    src/ColorMaps.cpp
    src/ColorMaps.h
    src/DrawingCanvas.cpp
    src/DrawingCanvas.h
    src/DrawingToolsWidget.cpp
    src/DrawingToolsWidget.h
    src/EncoderParametersWidget.cpp
    src/EncoderParametersWidget.h
    src/ImageWidget.cpp
    src/ImageWidget.h
    src/Spectrogram.cpp
    src/Spectrogram.h
    src/SpectrogramSettingsWidget.cpp
    src/SpectrogramSettingsWidget.h
    src/SpectrogramView.cpp
    src/SpectrogramView.h
    src/SpectrumEncoder.cpp
    src/SpectrumEncoder.h
    src/WavWriter.cpp
    src/WavWriter.h
    src/WaveformView.cpp
    src/WaveformView.h
)

target_link_libraries(QTSpectrumImageEncoder PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets Qt6::Multimedia)

set_target_properties(QTSpectrumImageEncoder PROPERTIES
    WIN32_EXECUTABLE ON
    VS_DEBUGGER_WORKING_DIRECTORY "$<TARGET_FILE_DIR:QTSpectrumImageEncoder>"
)

function(deploy_qt_plugin target plugin type)
    if(TARGET ${plugin})
        add_custom_command(TARGET ${target} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:${target}>/${type}"
            COMMAND ${CMAKE_COMMAND} -E copy_if_different "$<TARGET_FILE:${plugin}>" "$<TARGET_FILE_DIR:${target}>/${type}/"
            VERBATIM
        )
    endif()
endfunction()

deploy_qt_plugin(QTSpectrumImageEncoder Qt6::QWindowsIntegrationPlugin platforms)
deploy_qt_plugin(QTSpectrumImageEncoder Qt6::QModernWindowsStylePlugin styles)
deploy_qt_plugin(QTSpectrumImageEncoder Qt6::QJpegPlugin imageformats)

if(WIN32 AND DEFINED VCPKG_INSTALLED_DIR)
    add_custom_command(TARGET QTSpectrumImageEncoder POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${VCPKG_INSTALLED_DIR}/${VCPKG_TARGET_TRIPLET}$<$<CONFIG:Debug>:/debug>/bin/jpeg62.dll"
            "$<TARGET_FILE_DIR:QTSpectrumImageEncoder>/"
        VERBATIM
    )
endif()

set_property(DIRECTORY PROPERTY VS_STARTUP_PROJECT QTSpectrumImageEncoder)
