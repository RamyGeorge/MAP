#pragma once

#include "NonLInear/Distortion/distortion.h"
#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_audio_formats/juce_audio_formats.h>
#include <juce_audio_utils/juce_audio_utils.h>


class MainComponent : public juce::AudioAppComponent,
                        public juce::Slider::Listener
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
    

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MainComponent)
};
