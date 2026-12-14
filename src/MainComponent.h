#pragma once

#include "NonLInear/Distortion/distortion.h"
#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_audio_formats/juce_audio_formats.h>
#include <juce_audio_utils/juce_audio_utils.h>
#include "../dsp/MIsc/tuner/tuner.h"
#include "juce_events/juce_events.h"

class MainComponent : public juce::AudioAppComponent,
                        public juce::Slider::Listener,
                        public juce::Timer
{
public:
    MainComponent();
    ~MainComponent() override;

    void openButtonClicked();
    void loadAudioFile (const juce::File& file);
    void sliderValueChanged (juce::Slider* slider) override;
    void paint (juce::Graphics& g) override;
    void resized() override;

    void prepareToPlay (int samplesPerBlockExpected, double sampleRate) override;
    void getNextAudioBlock (const juce::AudioSourceChannelInfo& bufferToFill) override;
    void releaseResources() override;
    void timerCallback() override;

    // In MainComponent.h (private:)
    int position = 0; // Tracks playback position in fileBuffer
    float currentGain = 0.5f;
    float currentDrive = 0.5f;

    Distortion D;

private:
    juce::AudioFormatManager formatManager; // apparently this is suppose to handle the many different audio formats    
    std::unique_ptr<juce::FileChooser> fileChooser;
    juce::AudioBuffer<float> fileBuffer;
    juce::TextButton ChooseFilebutton;
    juce::Slider Volume;
    
    Tuner tuner;
    double currentSampleRate = 44100.0;
    int selectedTuningIndex = 0;

    
    int detectedHz = -1;
    float smoothedHz = -1.0f;
    int targetHz = -1;

    juce::TextButton tunerToggleButton { "Tuner: OFF" };
    juce::ComboBox tuningSelector;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MainComponent)
};
