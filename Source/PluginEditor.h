/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"
#include "ParameterHelper.h"

//==============================================================================
/**
*/
class PrFinalMUSAudioProcessorEditor  : public juce::AudioProcessorEditor
{
public:
    PrFinalMUSAudioProcessorEditor (PrFinalMUSAudioProcessor&);
    ~PrFinalMUSAudioProcessorEditor() override;

    //==============================================================================
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    // This reference is provided as a quick way for your editor to
    // access the processor object that created it.
    PrFinalMUSAudioProcessor& audioProcessor;
    juce::GenericAudioProcessorEditor genericAudioProcessorEditor;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PrFinalMUSAudioProcessorEditor)
};
