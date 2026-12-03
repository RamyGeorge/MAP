add_library(gain gain.cpp gain.h)


target_include_directories(gain PUBLIC
    "${PROJECT_SOURCE_DIR}/dsp"
    "${CMAKE_CURRENT_SOURCE_DIR}"
)

target_link_libraries(gain
    PUBLIC
        juce::juce_audio_basics
)
