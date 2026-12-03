add_library(distortion distortion.cpp distortion.h)


target_include_directories(distortion PUBLIC
    "${PROJECT_SOURCE_DIR}/dsp"
    "${CMAKE_CURRENT_SOURCE_DIR}"
)

target_link_libraries(distortion
    PUBLIC
        juce::juce_audio_basics
)
