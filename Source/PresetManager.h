/*
  ==============================================================================

    PresetManager.h
    Created: 15 May 2026 12:35:59pm
    Author:  Santi Ochoa

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>

class PresetManager
{
public:
    explicit PresetManager(juce::AudioProcessorValueTreeState& apvts);
    ~PresetManager();

    juce::StringArray getPresetNames() const;
    void loadPreset(int index);
    void saveCurrentAsPreset(const juce::String& name);
    void deletePreset(int index);
    int getNumBuiltInPresets() const { return builtInPresets.size(); }

private:
    juce::AudioProcessorValueTreeState& apvts;

    struct PresetData
    {
        juce::String name;
        float delayTime;
        float volume;
        float dry;
        float wet;
        juce::String delayMode;
        bool tempoSync;
        juce::String subdivision;
    };

    juce::Array<PresetData> builtInPresets;

    void applyPresetData(const PresetData& p);
    juce::File getUserPresetsDir() const;
    juce::Array<juce::File> getUserPresetFiles() const;
};
