add_library(tuner tuner.cpp tuner.h)


target_include_directories(tuner PUBLIC
    "${PROJECT_SOURCE_DIR}/dsp"
    "${CMAKE_CURRENT_SOURCE_DIR}"
)

target_link_libraries(tuner
    PUBLIC
        juce::juce_audio_basics
        juce::juce_audio_devices
)
