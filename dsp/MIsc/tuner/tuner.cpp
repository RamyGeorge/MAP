#include "tuner.h"
#include "juce_audio_basics/juce_audio_basics.h"
#include <cstdlib>
#include <juce_audio_devices/juce_audio_devices.h>
#include <vector>


auto calculatediff = [](juce::AudioBuffer<float>& buffer, int lag , int buffersize , int channelIndex = 0) {
    float total = 0.0f;

    
    const float * samplesInChannel = buffer.getReadPointer(channelIndex);
        
    for ( int sample = 0; sample < buffersize - lag; ++sample){
        float diff = samplesInChannel[sample] - samplesInChannel[sample + lag];
        total += diff * diff;
    }
        
    return total;
};

const std::vector<Tuning>& getGuitarTunings() {
    static const std::vector<Tuning> tunings = {
        { { 82, 110, 146, 196, 246, 329 } }, // E2 A2 D3 G3 B3 E4
        { { 77, 103, 138, 185, 233, 311 } }, // Eb2 Ab2 Db3 Gb3 Bb3 Eb4
        { { 73, 110, 146, 196, 246, 329 } }  // D2 A2 D3 G3 B3 E4
    };
    return tunings;
}


Tuner::Tuner() : isOn(false) {}

void Tuner::setBufferSize(int size) {
    this->buffersize = size;
}

void Tuner::toggle() {isOn = !isOn;}


/*
    Utilizing the YIN algorithim.
    
    "Define the difference function d(t, tau) as the squared difference between the signal at time t and the signal at time t + tau, summed over a window.
     A periodic signal has d equal to zero at exactly tau = T (one period) and at multiples of T.
     This looks equivalent to autocorrelation, and mathematically it nearly is, but the key distinction is what happens at tau = 0:
     the difference function is zero there (a signal is identical to itself), while the autocorrelation peaks there."

*/
int Tuner::pitchDetection(juce::AudioBuffer<float>& buffer, int samplerate, int numSamples) {

    if (buffer.getRMSLevel(0, 0, numSamples) < 0.01f) {
        return -1;
    }

    float threshold = 0.15f; // 0.15f is slightly more forgiving for real guitar signals than 0.1f
    float rsum = 0.0f;

    // Use numSamples instead of hardcoded 1024
    for (int lag = 1; lag < numSamples /2 ; ++lag) {
        float curdiff = calculatediff(buffer, lag, numSamples);
        rsum += curdiff;
        
        float derivative = (rsum == 0.0f) ? 1.0f : curdiff * lag / rsum;

        if (derivative < threshold) {
            float prevDiff = calculatediff(buffer, lag - 1, numSamples);
            float nextDiff = calculatediff(buffer, lag + 1, numSamples);
            float denom = 2.0f * (2.0f * curdiff - prevDiff - nextDiff);

            float better = (denom == 0.0f) ? (float)lag : lag + (nextDiff - prevDiff) / denom;
            
            return static_cast<int>(std::round(samplerate / better));
        }
    }
    return -1;
}


Tuning::Tuning(std::vector<int> freq) : stringFrequencies(freq) {}

int Tuning::resolveFrequencyFromInput(int hz) {
    int bestmatch = 0;
    int difference = 1 << 20; /*Some absurd Hz difference*/

    for(int guitarstring = 0 ; guitarstring < 6 ; ++guitarstring) {
        if (abs(hz-stringFrequencies[guitarstring]) < difference) {
            difference = abs(hz - stringFrequencies[guitarstring]);
            bestmatch = guitarstring;
        }
    }

    return stringFrequencies[bestmatch];
}

