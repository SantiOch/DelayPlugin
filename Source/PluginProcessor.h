/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "PresetManager.h"

//==============================================================================
/**
*/
class PrFinalMUSAudioProcessor  : public juce::AudioProcessor
{
public:
    juce::AudioProcessorValueTreeState apvts;
    PresetManager presetManager;
    juce::AudioBuffer<float> captureBuffer;
    juce::AudioBuffer<float> playbackBuffer;
    int capturePos  = 0;
    int playbackPos = 0;
    bool isPlaying  = false;
    juce::AudioBuffer<float> delayBuffer;
    int writePosition = 0;
    // Euclidean state
    std::vector<bool> euclideanPattern;
    int euclideanStep       = 0;  // current step in the pattern
    int euclideanSampleCount = 0; // samples elapsed in current step
    std::unordered_map<juce::String, float> mapa = {
        {"1/1",   4.0f},
        {"1/2",   2.0f},
        {"1/2.",  3.0f},        // puntillo
        {"1/4",   1.0f},
        {"1/4.",  1.5f},        // puntillo
        {"1/8",   0.5f},
        {"1/8.",  0.75f},       // puntillo
        {"1/8T",  1.0f / 3.0f}, // tresillo
        {"1/16",  0.25f},
        {"1/16T", 1.0f / 6.0f}  // tresillo
    };
    //==============================================================================
    PrFinalMUSAudioProcessor();
    ~PrFinalMUSAudioProcessor() override;

    //==============================================================================
    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

   #ifndef JucePlugin_PreferredChannelConfigurations
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
   #endif

    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    //==============================================================================
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    //==============================================================================
    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    //==============================================================================
    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int index, const juce::String& newName) override;

    //==============================================================================
    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

private:
    void processNormalDelay    (juce::AudioBuffer<float>& buffer, int delaySamples, int numSamples, int totalNumInputChannels, float volume);
    void processPingPongDelay  (juce::AudioBuffer<float>& buffer, int delaySamples, int numSamples, float volume);
    void processReverseDelay   (juce::AudioBuffer<float>& buffer, int delaySamples, int numSamples, int totalNumInputChannels, float volume);
    void processEuclideanDelay (juce::AudioBuffer<float>& buffer, int delaySamples, int numSamples, int totalNumInputChannels, float volume);
    static std::vector<bool> generateEuclidean(int pulses, int steps);
    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PrFinalMUSAudioProcessor)
};
