#include "AudioEffect.h"
#include <juce_audio_basics/juce_audio_basics.h>

class Gain : public AudioEffect {
    public:
    Gain(int);

    void addEffect(juce::AudioBuffer<float>&) noexcept override ;
    void setGain(int) noexcept;

    private:
    int GainMagnitude;
};