#include "MainComponent.h"
#include "NonLInear/Distortion/distortion.h"
#include <iostream>

MainComponent::MainComponent() : D(0.5f)
{
    setSize (1600, 900);

    formatManager.registerBasicFormats();

    addAndMakeVisible (ChooseFilebutton);
    ChooseFilebutton.setButtonText ("Open File");
    ChooseFilebutton.onClick = [this] { openButtonClicked(); };

    addAndMakeVisible (Volume);
    Volume.setRange (0.0, 20.0, 0.1); // Normalized 0.0 to 1.0 gain
    Volume.setValue (0.5);
    Volume.addListener (this);

    // Open audio device with 0 inputs and 2 outputs
    setAudioChannels (0, 2);
}

MainComponent::~MainComponent()
{
    // Always shut down audio before destroying member variables
    shutdownAudio();
}

void MainComponent::prepareToPlay (int samplesPerBlockExpected, double sampleRate)
{
    // Ready to play
}

void MainComponent::getNextAudioBlock (const juce::AudioSourceChannelInfo& bufferToFill)
{

    std::cout << "Callback running. Samples: "
              << bufferToFill.numSamples << '\n';

    auto numInputChannels = fileBuffer.getNumChannels();
    auto numOutputChannels = bufferToFill.buffer->getNumChannels();

    auto outputSamplesRemaining = bufferToFill.numSamples;
    auto outputSamplesOffset = bufferToFill.startSample;

    // If no file is loaded yet, output silence
    if (numInputChannels == 0 || fileBuffer.getNumSamples() == 0)
    {
        bufferToFill.clearActiveBufferRegion();
        return;
    }

    while (outputSamplesRemaining > 0)
    {
        auto bufferSamplesRemaining = fileBuffer.getNumSamples() - position;
        auto samplesThisTime = juce::jmin (outputSamplesRemaining, bufferSamplesRemaining);
        

        for (int channel = 0; channel < numOutputChannels; ++channel)
        {
            bufferToFill.buffer->copyFrom (channel,
                                           outputSamplesOffset,
                                           fileBuffer,
                                           channel % numInputChannels,
                                           position,
                                           samplesThisTime);

            // Apply Volume slider gain
            
        }
        
        D.addEffect(*bufferToFill.buffer);

        outputSamplesRemaining -= samplesThisTime;
        outputSamplesOffset += samplesThisTime;
        position += samplesThisTime;

        // Loop back to start when file ends
        if (position >= fileBuffer.getNumSamples())
            position = 0;
    }
}

void MainComponent::releaseResources()
{
    fileBuffer.setSize (0, 0);
}

void MainComponent::loadAudioFile (const juce::File& file)
{
    std::unique_ptr<juce::AudioFormatReader> reader (formatManager.createReaderFor (file));

    if (reader != nullptr)
    {
        // Temporarily clear buffer size so audio thread doesn't read mid-resize
        juce::AudioBuffer<float> tempBuffer ((int) reader->numChannels, (int) reader->lengthInSamples);
        reader->read (&tempBuffer, 0, (int) reader->lengthInSamples, 0, true, true);

        fileBuffer = std::move (tempBuffer);
        position = 0;

        std::cout << "Loaded: " << file.getFileName()
                  << " | Channels: " << reader->numChannels
                  << " | Samples: " << reader->lengthInSamples << "\n";
    }
}

void MainComponent::sliderValueChanged (juce::Slider* slider)
{
    if (slider == &Volume) {
        currentGain = (float) Volume.getValue();
        currentDrive = (float) Volume.getValue();
        D.setDrive(currentDrive);
    }
}

void MainComponent::paint (juce::Graphics& g)
{
    g.fillAll (getLookAndFeel().findColour (juce::ResizableWindow::backgroundColourId));

    g.setFont (juce::FontOptions (24.0f));
    g.setColour (juce::Colours::white);
    g.drawText ("Hello MAP!", getLocalBounds(), juce::Justification::centred, true);
}

void MainComponent::resized()
{
    auto sliderleft = 120;
    Volume.setBounds (sliderleft, 20, getWidth() - sliderleft - 10, 20);
    ChooseFilebutton.setBounds (sliderleft, 60, getWidth() - sliderleft - 20, 60);
}

void MainComponent::openButtonClicked()
{
    fileChooser = std::make_unique<juce::FileChooser> (
        "Select an audio file...",
        juce::File{},
        formatManager.getWildcardForAllFormats() // for any file type
    );

    auto chooserFlags = juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles;

    fileChooser->launchAsync (chooserFlags, [this] (const juce::FileChooser& fc)
    {
        auto file = fc.getResult();
        if (file != juce::File{})
            loadAudioFile (file);
    });
}
