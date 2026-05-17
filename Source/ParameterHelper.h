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
                juce::ParameterID("delayTime", 1), "Delay Time", 1.0f, 2000.0f, 400.0f),
            std::make_unique<juce::AudioParameterFloat>(
                juce::ParameterID("volume", 1), "Volume", 0.0f, 1.0f, 0.8f),
            std::make_unique<juce::AudioParameterFloat>(
                juce::ParameterID("dry", 1), "Dry", 0.0f, 1.0f, 1.0f),
            std::make_unique<juce::AudioParameterFloat>(
                juce::ParameterID("wet", 1), "Wet", 0.0f, 1.0f, 1.0f),
            std::make_unique<juce::AudioParameterChoice>(
                juce::ParameterID("delayMode", 1), "Delay Mode", juce::StringArray {
                    "Stereo", "Ping Pong", "Reverse", "Euclidean"
                }, 0),
            std::make_unique<juce::AudioParameterBool>(
                juce::ParameterID("tempoSync", 1), "Tempo Sync", false),
            std::make_unique<juce::AudioParameterChoice>(
                juce::ParameterID("subdivision", 1), "Subdivision", juce::StringArray {
                    "1/1","1/2","1/2.","1/4","1/4.","1/8","1/8.","1/8T","1/16","1/16T"
                }, 0),
            std::make_unique<juce::AudioParameterInt>(
                juce::ParameterID("euclideanPulses", 1), "Euclidean Pulses", 1, 16, 3),
            std::make_unique<juce::AudioParameterInt>(
                juce::ParameterID("euclideanSteps", 1), "Euclidean Steps", 1, 16, 8)
        };
    }
};
}
