/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"

class PrFinalMUSAudioProcessorEditor : public juce::AudioProcessorEditor,
                                       public juce::AudioProcessorValueTreeState::Listener
{
public:
    PrFinalMUSAudioProcessorEditor (PrFinalMUSAudioProcessor&);
    ~PrFinalMUSAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;
    void parameterChanged(const juce::String&, float) override;
    void forEachParameterId(const std::function<void(const char*)>& fn);
private:
    PrFinalMUSAudioProcessor& audioProcessor;
    juce::GenericAudioProcessorEditor genericAudioProcessorEditor;

    juce::ComboBox presetBox;
    juce::TextButton saveButton   { "Save" };
    juce::TextButton deleteButton { "Delete" };

    void refreshPresetBox();
    bool isLoadingPreset = false;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PrFinalMUSAudioProcessorEditor)
};
