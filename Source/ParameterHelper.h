/*
  ==============================================================================

    ParameterHelper.h
    Created: 7 May 2026 2:19:25pm
    Author:  Santi Ochoa

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>

namespace Utility {
class ParameterHelper {
    public:
    ParameterHelper() = delete;
        
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout() {
        return juce::AudioProcessorValueTreeState::ParameterLayout{
            std::make_unique<juce::AudioParameterFloat>(
                juce::ParameterID("delayTime", 1),
                "Delay Time",
                1.0f, 2000.0f, 400.0f),
            std::make_unique<juce::AudioParameterFloat>(
                juce::ParameterID("volume", 1),
                "Volume",
                0.0f, 1.0f, 0.8f),
            std::make_unique<juce::AudioParameterBool>(
                juce::ParameterID("reverseMode", 1),
                "Reverse Mode",
                true),
            std::make_unique<juce::AudioParameterBool>(
                juce::ParameterID("tempoSync", 1),
                "Tempo Sync",
                false),
            std::make_unique<juce::AudioParameterInt>(
                juce::ParameterID("subdivision", 1),
                "Subdivision",
                1, 10, 4)
        };
    }
};
}
