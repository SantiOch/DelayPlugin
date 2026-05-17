/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

PrFinalMUSAudioProcessorEditor::PrFinalMUSAudioProcessorEditor (PrFinalMUSAudioProcessor& p) :
                                                                AudioProcessorEditor (&p),
                                                                audioProcessor (p),
                                                                genericAudioProcessorEditor(p) {
    addAndMakeVisible(genericAudioProcessorEditor);
    addAndMakeVisible(presetBox);
    addAndMakeVisible(saveButton);
    addAndMakeVisible(deleteButton);

    refreshPresetBox();
    presetBox.setTextWhenNothingSelected("No Preset Selected");

    presetBox.onChange = [this] {
        int index = presetBox.getSelectedItemIndex();
        if (index >= 0) {
            isLoadingPreset = true;
            audioProcessor.presetManager.loadPreset(index);
            isLoadingPreset = false;
            deleteButton.setEnabled(index >= audioProcessor.presetManager.getNumBuiltInPresets());
        }
    };

    deleteButton.setEnabled(false);
    deleteButton.onClick = [this] {
        int index = presetBox.getSelectedItemIndex();
        if (index >= audioProcessor.presetManager.getNumBuiltInPresets()) {
            audioProcessor.presetManager.deletePreset(index);
            refreshPresetBox();
            presetBox.setSelectedId(0, juce::dontSendNotification);
            deleteButton.setEnabled(false);
        }
    };

    saveButton.onClick = [this] {
        auto* dialog = new juce::AlertWindow("Save Preset", "Enter preset name:", juce::MessageBoxIconType::NoIcon);
        dialog -> addTextEditor("name", "", "Name:");
        dialog -> addButton("Save",   1, juce::KeyPress(juce::KeyPress::returnKey));
        dialog -> addButton("Cancel", 0, juce::KeyPress(juce::KeyPress::escapeKey));
        dialog -> enterModalState(true, juce::ModalCallbackFunction::create([this, dialog](int result) {
            if (result == 1) {
                auto name = dialog->getTextEditorContents("name");
                if (name.isNotEmpty()) {
                    audioProcessor.presetManager.saveCurrentAsPreset(name);
                    refreshPresetBox();
                }
            }
            delete dialog;
        }), false);
    };

    setResizable(true, true);
    setSize(600, 540);
    forEachParameterId([this](const char* id) {
        audioProcessor.apvts.addParameterListener(id, this);
    });
}

PrFinalMUSAudioProcessorEditor::~PrFinalMUSAudioProcessorEditor() {
    forEachParameterId([this](const char* id) { audioProcessor.apvts.removeParameterListener(id, this); });
}

void PrFinalMUSAudioProcessorEditor::parameterChanged(const juce::String&, float) {
    if (isLoadingPreset) return;
    juce::MessageManager::callAsync([this] {
        presetBox.setSelectedId(0, juce::dontSendNotification);
        deleteButton.setEnabled(false);
    });
}

void PrFinalMUSAudioProcessorEditor::forEachParameterId(const std::function<void(const char*)>& fn) {
    for (auto id : { "delayTime", "volume", "dry", "wet", "delayMode", "tempoSync", "subdivision", "euclideanPulses", "euclideanSteps" })
        fn(id);
}

void PrFinalMUSAudioProcessorEditor::refreshPresetBox() {
    presetBox.clear(juce::dontSendNotification);
    auto names = audioProcessor.presetManager.getPresetNames();
    int numBuiltIn = audioProcessor.presetManager.getNumBuiltInPresets();
    for (int i = 0; i < names.size(); ++i) {
        // Separate built-ins from user presets visually
        if (i == numBuiltIn && numBuiltIn > 0)
            presetBox.addSeparator();
        presetBox.addItem(names[i], i + 1);
    }
}

void PrFinalMUSAudioProcessorEditor::paint (juce::Graphics& g) {
    g.fillAll(getLookAndFeel().findColour(juce::ResizableWindow::backgroundColourId));
}

void PrFinalMUSAudioProcessorEditor::resized() {
    auto area = getLocalBounds().reduced(8);
    auto topBar = area.removeFromTop(30);
    presetBox.setBounds(topBar.removeFromLeft(topBar.getWidth() - 140).reduced(0, 2));
    saveButton.setBounds(topBar.removeFromLeft(70).reduced(2));
    deleteButton.setBounds(topBar.reduced(2));
    genericAudioProcessorEditor.setBounds(area);
}
