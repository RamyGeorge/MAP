#include "gain.h"
#include "juce_audio_basics/juce_audio_basics.h"
#include <memory>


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