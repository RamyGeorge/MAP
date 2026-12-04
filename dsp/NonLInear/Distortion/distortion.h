#pragma once

#include "AudioEffect.h"
#include "juce_audio_basics/juce_audio_basics.h"
#include <cmath>


/*

    A first naive attempt at distortion. Im simply using a non linear Tanh() to achieve this
    y[n] = tanh(g * x[n])

*/
class Distortion : public AudioEffect
{
    public:
    Distortion(float); // the
    void addEffect(juce::AudioBuffer<float>&) override;
    void setDrive(float) noexcept;
    
    private:
    float drive;

};