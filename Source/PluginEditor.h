/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"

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
    juce::Slider delaySlider, volumeSlider;
    juce::Label delayLabel, volumeLabel;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> delayAttach, volumeAttach;
    juce::ToggleButton reverseButton;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> reverseAttach;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PrFinalMUSAudioProcessorEditor)
};
