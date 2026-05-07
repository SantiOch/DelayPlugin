/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
PrFinalMUSAudioProcessorEditor::PrFinalMUSAudioProcessorEditor (PrFinalMUSAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p), genericAudioProcessorEditor(p)
{
    // Make sure that before the constructor has finished, you've set the
    // editor's size to whatever you need it to be.
    addAndMakeVisible(genericAudioProcessorEditor);
    setResizable(true, true);
    setSize(600, 500);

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
    genericAudioProcessorEditor.setBounds(getLocalBounds()
                                          .withSizeKeepingCentre(getLocalBounds()
                                                                 .proportionOfWidth(0.9f),
                                                                 getLocalBounds().proportionOfHeight(0.5f)));
}

