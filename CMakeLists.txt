cmake_minimum_required (VERSION 3.22)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

project(MAP VERSION 1.0.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_subdirectory(JUCE)
add_subdirectory(dsp/Dynamics/Gain)
add_subdirectory(dsp/NonLInear/Distortion)
add_subdirectory(dsp/MIsc/tuner)   

add_executable(main 
    src/main.cpp
    src/MainComponent.cpp)

target_include_directories(main PRIVATE
    src
    dsp
    dsp/NonLInear/Distortion
    dsp/MIsc/tuner)

target_link_libraries(main PRIVATE
    curl
    juce::juce_gui_basics
    juce::juce_audio_basics
    juce::juce_audio_formats
    juce::juce_audio_utils  
    juce::juce_audio_devices
    gain
    distortion
    tuner)


target_compile_definitions(main
    PRIVATE
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_MODAL_LOOPS_PERMITTED=1
        JUCE_USE_GTK=0)
