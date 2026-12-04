#include "distortion.h"
#include <cmath>

Distortion::Distortion(float d) : drive(d) {}

void Distortion::setDrive(float d) noexcept {
    drive = (d >= 0 ? d : 0);
}

void Distortion::addEffect(juce::AudioBuffer<float>& buffer)  {
    // fetch the current drive and use it for each sample on each channel
    const int channelnum = buffer.getNumChannels();
    const int samplenum = buffer.getNumSamples();
    int  currentchannel;
    for (currentchannel = 0 ; currentchannel < channelnum; currentchannel++) {
        int cursample;
        float * samples = buffer.getWritePointer(currentchannel);
        for (cursample = 0; cursample < samplenum ; cursample++) {
            samples[cursample]  = std::tanh(drive * samples[cursample]) / std::tanh(drive); ;
        }
    }

}