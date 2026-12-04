#pragma once

#include "juce_audio_basics/juce_audio_basics.h"
/*
    Base class for any audio effect to be created
    override addEffect() with your logic
*/

class AudioEffect {
    public :
    AudioEffect() = default;
    virtual void addEffect(juce::AudioBuffer<float>&) = 0;
    ~AudioEffect() = default;
    
};