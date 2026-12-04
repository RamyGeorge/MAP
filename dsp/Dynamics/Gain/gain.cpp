#include "gain.h"
#include "juce_audio_basics/juce_audio_basics.h"

/*
    Probably one of the easier effects to get done which is why is started with it
    given a digital signal x[t] gain simply does scalar multipilcation for each sample
    y[t] = G * x[t]

*/
Gain::Gain(int GM) : GainMagnitude(GM) {};
void Gain::addEffect(juce::AudioBuffer<float>& buffer) noexcept {
    int channelCount = buffer.getNumChannels();
    
    while (channelCount--) {
        int samplecount = buffer.getNumSamples();
        float * samples = buffer.getWritePointer(channelCount);

        while (samplecount--) {
            *samples = static_cast<float>(*samples * GainMagnitude);
        }
    }
}

void Gain::setGain(int GM) noexcept {
    GainMagnitude = GM;
}