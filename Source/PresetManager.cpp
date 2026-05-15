/*
  ==============================================================================

    PresetManager.cpp
    Created: 15 May 2026 12:36:31pm
    Author:  Santi Ochoa

  ==============================================================================
*/

#include "PresetManager.h"

PresetManager::PresetManager(juce::AudioProcessorValueTreeState& a) : apvts(a)
{
    builtInPresets.add({ "Clean Stereo",  400.0f, 0.8f, 1.0f, 1.0f, "Stereo",    false, "1/4" });
    builtInPresets.add({ "Ping Pong 1/8", 250.0f, 0.7f, 1.0f, 1.0f, "Ping Pong", true,  "1/8" });
    builtInPresets.add({ "Reverse Wash",  800.0f, 0.7f, 1.0f, 0.8f, "Reverse",   false, "1/4" });
}

PresetManager::~PresetManager() {}

static void setChoice(juce::AudioProcessorValueTreeState& apvts,
                      const juce::String& id, const juce::String& text)
{
    if (auto* param = dynamic_cast<juce::AudioParameterChoice*>(apvts.getParameter(id)))
    {
        int index = param->choices.indexOf(text);
        if (index >= 0)
            param->setValueNotifyingHost(param->convertTo0to1(index));
    }
}

void PresetManager::applyPresetData(const PresetData& p)
{
    apvts.getParameter("delayTime")->setValueNotifyingHost(
        apvts.getParameterRange("delayTime").convertTo0to1(p.delayTime));
    apvts.getParameter("volume")->setValueNotifyingHost(
        apvts.getParameterRange("volume").convertTo0to1(p.volume));
    apvts.getParameter("dry")->setValueNotifyingHost(p.dry);
    apvts.getParameter("wet")->setValueNotifyingHost(p.wet);
    apvts.getParameter("tempoSync")->setValueNotifyingHost(p.tempoSync ? 1.0f : 0.0f);
    setChoice(apvts, "delayMode",   p.delayMode);
    setChoice(apvts, "subdivision", p.subdivision);
}

juce::File PresetManager::getUserPresetsDir() const
{
    return juce::File::getSpecialLocation(juce::File::userApplicationDataDirectory)
               .getChildFile("Application Support/PrFinalMUS/Presets");
}

juce::Array<juce::File> PresetManager::getUserPresetFiles() const
{
    auto dir = getUserPresetsDir();
    if (!dir.exists()) return {};
    return dir.findChildFiles(juce::File::findFiles, false, "*.xml");
}

juce::StringArray PresetManager::getPresetNames() const
{
    juce::StringArray names;
    for (auto& p : builtInPresets)
        names.add(p.name);
    for (auto& f : getUserPresetFiles())
        names.add(f.getFileNameWithoutExtension());
    return names;
}

void PresetManager::loadPreset(int index)
{
    if (index < builtInPresets.size())
    {
        applyPresetData(builtInPresets[index]);
        return;
    }

    auto files = getUserPresetFiles();
    int userIndex = index - builtInPresets.size();
    if (userIndex < files.size())
        if (auto xml = juce::XmlDocument::parse(files[userIndex]))
            apvts.replaceState(juce::ValueTree::fromXml(*xml));
}

void PresetManager::deletePreset(int index)
{
    int userIndex = index - builtInPresets.size();
    auto files = getUserPresetFiles();
    if (userIndex >= 0 && userIndex < files.size())
        files[userIndex].deleteFile();
}

void PresetManager::saveCurrentAsPreset(const juce::String& name)
{
    auto dir = getUserPresetsDir();
    dir.getParentDirectory().createDirectory();
    dir.createDirectory();
    if (auto xml = apvts.copyState().createXml())
        xml->writeTo(dir.getChildFile(name + ".xml"));
}
