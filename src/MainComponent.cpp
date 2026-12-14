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
    Volume.setRange (0.0, 20.0, 0.1);
    Volume.setValue (0.5);
    Volume.addListener (this);

    // Tuner Toggle Button
    addAndMakeVisible (tunerToggleButton);
    tunerToggleButton.onClick = [this] {
        tuner.toggle();
        tunerToggleButton.setButtonText (tuner.isOn ? "Tuner: ON" : "Tuner: OFF");
    };

    // Tuning Selector
    addAndMakeVisible (tuningSelector);
    tuningSelector.addItem ("Standard (E A D G B E)", 1);
    tuningSelector.addItem ("Eb Standard (Eb Ab Db Gb Bb Eb)", 2);
    tuningSelector.addItem ("Drop D (D A D G B E)", 3);
    tuningSelector.setSelectedId (1);
    tuningSelector.onChange = [this] {
        selectedTuningIndex = tuningSelector.getSelectedId() - 1;
    };

    // Refresh UI 30 times per second
    startTimerHz (12);

    setAudioChannels (1, 2);
}

MainComponent::~MainComponent()
{
    stopTimer();
    shutdownAudio();
}

void MainComponent::prepareToPlay (int samplesPerBlockExpected, double sampleRate)
{
    currentSampleRate = sampleRate;
    tuner.setBufferSize (samplesPerBlockExpected);
}

void MainComponent::getNextAudioBlock (const juce::AudioSourceChannelInfo& bufferToFill)
{
    auto numFileChannels = fileBuffer.getNumChannels();
    auto numOutputChannels = bufferToFill.buffer->getNumChannels();

    // run the tuner on the live mic/guitar input
    if (numFileChannels == 0 || fileBuffer.getNumSamples() == 0)
    {
        if (tuner.isOn && bufferToFill.buffer->getNumChannels() > 0)
        {
            detectedHz = tuner.pitchDetection (*bufferToFill.buffer,
                                               static_cast<int> (currentSampleRate),
                                               bufferToFill.numSamples);

            if (detectedHz > 0)
            {
                const auto& tunings = getGuitarTunings();
                Tuning activeTuning = tunings[selectedTuningIndex];
                targetHz = activeTuning.resolveFrequencyFromInput (detectedHz);
            }
            else
            {
                targetHz = -1;
            }
        }

        // Clear the output buffer so your mic doesn't feed back into your speakers
        bufferToFill.clearActiveBufferRegion();
        return;
    }

    // 2. If an audio file IS loaded, play it and run the tuner on the file audio
    auto outputSamplesRemaining = bufferToFill.numSamples;
    auto outputSamplesOffset = bufferToFill.startSample;

    while (outputSamplesRemaining > 0)
    {
        auto bufferSamplesRemaining = fileBuffer.getNumSamples() - position;
        auto samplesThisTime = juce::jmin (outputSamplesRemaining, bufferSamplesRemaining);

        for (int channel = 0; channel < numOutputChannels; ++channel)
        {
            bufferToFill.buffer->copyFrom (channel,
                                           outputSamplesOffset,
                                           fileBuffer,
                                           channel % numFileChannels,
                                           position,
                                           samplesThisTime);
        }

        if (tuner.isOn)
        {
            detectedHz = tuner.pitchDetection (*bufferToFill.buffer,
                                               static_cast<int> (currentSampleRate),
                                               bufferToFill.numSamples);

            if (detectedHz > 0)
            {
                const auto& tunings = getGuitarTunings();
                Tuning activeTuning = tunings[selectedTuningIndex];
                targetHz = activeTuning.resolveFrequencyFromInput (detectedHz);
            }
            else
            {
                targetHz = -1;
            }
        }

        D.addEffect (*bufferToFill.buffer);

        outputSamplesRemaining -= samplesThisTime;
        outputSamplesOffset += samplesThisTime;
        position += samplesThisTime;

        if (position >= fileBuffer.getNumSamples())
            position = 0;
    }
}


void MainComponent::timerCallback()
{
    if (tuner.isOn && detectedHz > 0)
    {
        // Ignore wild octave jumps (> 50 Hz) unless starting a new note
        if (smoothedHz < 0.0f || std::abs (detectedHz - smoothedHz) > 50.0f)
            smoothedHz = static_cast<float> (detectedHz);
        else
            // Exponential smoothing: 80% old value + 20% new value
            smoothedHz = (0.9f * smoothedHz) + (0.1f * static_cast<float> (detectedHz));
    }
    else
    {
        smoothedHz = -1.0f;
    }

    repaint();
}

void MainComponent::paint (juce::Graphics& g)
{
    g.fillAll (getLookAndFeel().findColour (juce::ResizableWindow::backgroundColourId));
    g.setFont (juce::FontOptions (24.0f));

    juce::String statusText = "Tuner Off or No Pitch Detected";
    g.setColour (juce::Colours::white);

    int displayHz = static_cast<int> (std::round (smoothedHz));

    if (tuner.isOn && displayHz > 0)
    {
        statusText = "Detected: " + juce::String (displayHz) + " Hz  |  Target String: " + juce::String (targetHz) + " Hz";

        if (std::abs (displayHz - targetHz) <= 1)
            g.setColour (juce::Colours::limegreen);
        else
            g.setColour (juce::Colours::orange);
    }

    g.drawText (statusText, getLocalBounds(), juce::Justification::centred, true);
}
void MainComponent::resized()
{
    auto sliderleft = 120;
    Volume.setBounds (sliderleft, 20, getWidth() - sliderleft - 10, 20);
    ChooseFilebutton.setBounds (sliderleft, 60, getWidth() - sliderleft - 20, 60);

    tunerToggleButton.setBounds (sliderleft, 140, 150, 40);
    tuningSelector.setBounds (sliderleft + 170, 140, 250, 40);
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

void MainComponent::openButtonClicked()
{
    fileChooser = std::make_unique<juce::FileChooser> (
        "Select an audio file...",
        juce::File{},
        formatManager.getWildcardForAllFormats()
    );

    auto chooserFlags = juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles;

    fileChooser->launchAsync (chooserFlags, [this] (const juce::FileChooser& fc)
    {
        auto file = fc.getResult();
        if (file != juce::File{})
            loadAudioFile (file);
    });
}