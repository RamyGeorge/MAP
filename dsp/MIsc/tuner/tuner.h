#pragma once

#include <juce_audio_basics/juce_audio_basics.h>

class Tuner {
    
    int buffersize = 2048;

    public:
        bool isOn;

        Tuner();
        void toggle();
        void setBufferSize(int);
        int pitchDetection(juce::AudioBuffer<float>&, int, int);
};

class Tuning {
    std::vector<int> stringFrequencies;
    public:
    Tuning(std::vector<int>);
    int resolveFrequencyFromInput(int);
};

const std::vector<Tuning>& getGuitarTunings();