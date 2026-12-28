cmake_minimum_required(VERSION 3.22)
project(PadForge VERSION 1.0.0 LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

# Usa una copia local de JUCE (-DJUCE_DIR=...) o la descarga.
if(JUCE_DIR)
    add_subdirectory(${JUCE_DIR} juce)
else()
    include(FetchContent)
    FetchContent_Declare(juce GIT_REPOSITORY https://github.com/juce-framework/JUCE GIT_TAG master GIT_SHALLOW TRUE)
    FetchContent_MakeAvailable(juce)
endif()

juce_add_plugin(PadForge
    COMPANY_NAME "Sample Drum"
    PLUGIN_MANUFACTURER_CODE Pdfg
    PLUGIN_CODE Pf01
    FORMATS VST3
    PRODUCT_NAME "Sample Drum"
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
    VST3_CATEGORIES Instrument Sampler Drum
    COPY_PLUGIN_AFTER_BUILD FALSE)

target_sources(PadForge PRIVATE Source/Plugin.cpp)
target_compile_definitions(PadForge PUBLIC
    JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_VST3_CAN_REPLACE_VST2=0
    JUCE_USE_XRANDR=0 JUCE_USE_XINERAMA=0 JUCE_USE_XCURSOR=0 JUCE_USE_XINPUT=0)
if(DEFINED ENV{GITHUB_RUN_NUMBER})
    target_compile_definitions(PadForge PRIVATE SD_BUILD=$ENV{GITHUB_RUN_NUMBER})
endif()
target_link_libraries(PadForge
    PRIVATE juce::juce_audio_processors juce::juce_audio_formats juce::juce_gui_extra
    PUBLIC juce::juce_recommended_config_flags juce::juce_recommended_warning_flags)
