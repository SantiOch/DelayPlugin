/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
PrFinalMUSAudioProcessorEditor::PrFinalMUSAudioProcessorEditor (PrFinalMUSAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    // Make sure that before the constructor has finished, you've set the
    // editor's size to whatever you need it to be.
    setSize (400, 300);
    
    delaySlider.setSliderStyle(juce::Slider::LinearVertical);
    delaySlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 60, 20);

    delayLabel.setText("Delay", juce::NotificationType::dontSendNotification);
    delayLabel.attachToComponent(&delaySlider, false);
    
    volumeSlider.setSliderStyle(juce::Slider::LinearVertical);
    volumeSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 60, 20);

    volumeLabel.setText("Volume", juce::NotificationType::dontSendNotification);
    volumeLabel.attachToComponent(&volumeSlider, false);
    
    addAndMakeVisible(delaySlider);
    addAndMakeVisible(delayLabel);
    addAndMakeVisible(volumeSlider);
    addAndMakeVisible(volumeLabel);
    
    delayAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(audioProcessor.apvts, "delayTime", delaySlider);
    
    volumeAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(audioProcessor.apvts, "volume", volumeSlider);

    reverseButton.setButtonText("Reverse Delay");
    addAndMakeVisible(reverseButton);
    reverseAttach = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(audioProcessor.apvts, "reverseMode", reverseButton);
}

PrFinalMUSAudioProcessorEditor::~PrFinalMUSAudioProcessorEditor()
{
}

//==============================================================================
void PrFinalMUSAudioProcessorEditor::paint (juce::Graphics& g)
{
    // (Our component is opaque, so we must completely fill the background with a solid colour)
    g.fillAll (getLookAndFeel().findColour (juce::ResizableWindow::backgroundColourId));

    // g.setColour (juce::Colours::white);
    // g.setFont (juce::FontOptions (15.0f));
    // g.drawFittedText ("Esto es dentro de PrFinalMUSAudioProcessorEditor::paint", getLocalBounds(), juce::Justification::centred, 1);
}

void PrFinalMUSAudioProcessorEditor::resized()
{
    // This is generally where you'll want to lay out the positions of any
    // subcomponents in your editor..
    delaySlider.setBounds(20, 80, 100, 100);
    volumeSlider.setBounds(120, 80, 100, 100);
    reverseButton.setBounds(20, 200, 150, 24);
}

