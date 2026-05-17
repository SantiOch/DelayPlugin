/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"
#include "ParameterHelper.h"

//==============================================================================
PrFinalMUSAudioProcessor::PrFinalMUSAudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
      : AudioProcessor (BusesProperties()
                     #if ! JucePlugin_IsMidiEffect
                      #if ! JucePlugin_IsSynth
                       .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                      #endif
                       .withOutput ("Output", juce::AudioChannelSet::stereo(), true)
                     #endif
                       ),
                        apvts(*this, nullptr, ProjectInfo::projectName, Utility::ParameterHelper::createParameterLayout()),
                        presetManager(apvts)
#endif
{
}

PrFinalMUSAudioProcessor::~PrFinalMUSAudioProcessor() {}

//==============================================================================
const juce::String PrFinalMUSAudioProcessor::getName() const {
    return JucePlugin_Name;
}

bool PrFinalMUSAudioProcessor::acceptsMidi() const {
   #if JucePlugin_WantsMidiInput
    return true;
   #else
    return false;
   #endif
}

bool PrFinalMUSAudioProcessor::producesMidi() const {
   #if JucePlugin_ProducesMidiOutput
    return true;
   #else
    return false;
   #endif
}

bool PrFinalMUSAudioProcessor::isMidiEffect() const {
   #if JucePlugin_IsMidiEffect
    return true;
   #else
    return false;
   #endif
}

double PrFinalMUSAudioProcessor::getTailLengthSeconds() const {
    return 0.0;
}

int PrFinalMUSAudioProcessor::getNumPrograms() {
    return 1;   // NB: some hosts don't cope very well if you tell them there are 0 programs,
                // so this should be at least 1, even if you're not really implementing programs.
}

int PrFinalMUSAudioProcessor::getCurrentProgram() {
    return 0;
}

void PrFinalMUSAudioProcessor::setCurrentProgram (int index){}

const juce::String PrFinalMUSAudioProcessor::getProgramName (int index){
    return {};
}

void PrFinalMUSAudioProcessor::changeProgramName (int index, const juce::String& newName){}

//==============================================================================
void PrFinalMUSAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock) {
    // Use this method as the place to do any pre-playback
    // initialisation that you need..
    int maxDelaySamples = (int)(sampleRate * 4.0);
    captureBuffer.setSize(getTotalNumOutputChannels(), maxDelaySamples);
    playbackBuffer.setSize(getTotalNumOutputChannels(), maxDelaySamples);
    captureBuffer.clear();
    playbackBuffer.clear();
    capturePos = 0; playbackPos = 0; isPlaying = false;
    delayBuffer.setSize(getTotalNumOutputChannels(), maxDelaySamples);
    delayBuffer.clear();
    writePosition = 0;
    euclideanStep = 0; euclideanSampleCount = 0; euclideanPattern.clear();
}

void PrFinalMUSAudioProcessor::releaseResources() {
    // When playback stops, you can use this as an opportunity to free up any
    // spare memory, etc.
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool PrFinalMUSAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const {
  #if JucePlugin_IsMidiEffect
    juce::ignoreUnused (layouts);
    return true;
  #else
    // This is the place where you check if the layout is supported.
    // In this template code we only support mono or stereo.
    // Some plugin hosts, such as certain GarageBand versions, will only
    // load plugins that support stereo bus layouts.
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
     && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    // This checks if the input layout matches the output layout
   #if ! JucePlugin_IsSynth
    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;
   #endif

    return true;
  #endif
}
#endif

void PrFinalMUSAudioProcessor::processReverseDelay(juce::AudioBuffer<float> &buffer,
                                                   int delaySamples,
                                                   int numSamples,
                                                   int totalNumInputChannels,
                                                   float volume) {
    for (int i = 0; i < numSamples; ++i) {
        for (int ch = 0; ch < totalNumInputChannels; ++ch) {
            captureBuffer.getWritePointer(ch)[capturePos] = buffer.getReadPointer(ch)[i];
            buffer.getWritePointer(ch)[i] = isPlaying ? playbackBuffer.getReadPointer(ch)[playbackPos] * volume : 0.0f;
        }
        if (isPlaying && ++playbackPos >= delaySamples) {
            isPlaying = false;
            playbackPos = 0;
        }
        if (++capturePos >= delaySamples) {
            for (int ch = 0; ch < totalNumInputChannels; ++ch) {
                auto* cap = captureBuffer.getReadPointer(ch);
                auto* pb  = playbackBuffer.getWritePointer(ch);
                for (int j = 0; j < delaySamples; ++j)
                    pb[j] = cap[delaySamples - 1 - j];
            }
            capturePos = 0; playbackPos = 0; isPlaying = true;
        }
    }
}

void PrFinalMUSAudioProcessor::processPingPongDelay(juce::AudioBuffer<float> &buffer,
                                                    int delaySamples,
                                                    int numSamples,
                                                    float volume) {
    int bufferSize = delayBuffer.getNumSamples();
    auto* delayL = delayBuffer.getWritePointer(0);
    auto* delayR = delayBuffer.getWritePointer(1);
    auto* outL = buffer.getWritePointer(0);
    auto* outR = buffer.getWritePointer(1);
    int localWritePos = writePosition;

    for (int i = 0; i < numSamples; ++i) {
        float mono = (outL[i] + outR[i]) * 0.5f;
        int readPos = (localWritePos - delaySamples + bufferSize) % bufferSize;

        float echoL = delayL[readPos] * volume;
        float echoR = delayR[readPos] * volume;

        delayL[localWritePos] = mono + echoR;
        delayR[localWritePos] = echoL;

        outL[i] = echoL;
        outR[i] = echoR;

        if (++localWritePos >= bufferSize) localWritePos = 0;
    }
    writePosition = (writePosition + numSamples) % bufferSize;
}

void PrFinalMUSAudioProcessor::processNormalDelay(juce::AudioBuffer<float> &buffer,
                                                  int delaySamples,
                                                  int numSamples,
                                                  int totalNumInputChannels,
                                                  float volume) {
    int bufferSize = delayBuffer.getNumSamples();
    for (int channel = 0; channel < totalNumInputChannels; ++channel) {
        auto* channelData = buffer.getWritePointer(channel);
        auto* delayData   = delayBuffer.getWritePointer(channel);
        int localWritePos = writePosition;
        for (int i = 0; i < numSamples; ++i) {
            int readPos = (localWritePos - delaySamples + bufferSize) % bufferSize;
            delayData[localWritePos] = channelData[i];
            channelData[i] = delayData[readPos] * volume;
            if (++localWritePos >= bufferSize) localWritePos = 0;
        }
    }
    writePosition = (writePosition + numSamples) % delayBuffer.getNumSamples();
}

// Bjorklund algorithm: distributes `pulses` as evenly as possible across `steps`
std::vector<bool> PrFinalMUSAudioProcessor::generateEuclidean(int pulses, int steps) {
    if (pulses <= 0) return std::vector<bool>(steps, false);
    if (pulses >= steps) return std::vector<bool>(steps, true);

    std::vector<int> counts(steps, 0);
    std::vector<int> remainders(steps, 0);

    int divisor = steps - pulses;
    remainders[0] = pulses;
    int level = 0;

    do {
        counts[level] = divisor / remainders[level];
        remainders[level + 1] = divisor % remainders[level];
        divisor = remainders[level];
        ++level;
    } while (remainders[level] > 1);
    counts[level] = divisor;

    std::function<void(int, std::vector<bool>&, int&)> build = [&](int lv, std::vector<bool>& result, int& idx) {
        if (lv == -1) { result[idx++] = false; }
        else if (lv == -2) { result[idx++] = true; }
        else {
            for (int i = 0; i < counts[lv]; ++i) build(lv - 1, result, idx);
            if (remainders[lv] != 0) build(lv - 2, result, idx);
        }
    };

    std::vector<bool> result(steps);
    int idx = 0;
    build(level, result, idx);
    return result;
}

void PrFinalMUSAudioProcessor::processEuclideanDelay(juce::AudioBuffer<float>& buffer,
                                                     int delaySamples,
                                                     int numSamples,
                                                     int totalNumInputChannels,
                                                     float volume) {
    int bufferSize  = delayBuffer.getNumSamples();
    int patternSize = (int)euclideanPattern.size();
    if (patternSize == 0) return;

    int localStep  = euclideanStep;
    int localCount = euclideanSampleCount;
    int localWritePos = writePosition;

    for (int i = 0; i < numSamples; ++i) {
        int readPos = (localWritePos - delaySamples + bufferSize) % bufferSize;

        for (int ch = 0; ch < totalNumInputChannels; ++ch) {
            float echo = delayBuffer.getReadPointer(ch)[readPos] * volume;
            delayBuffer.getWritePointer(ch)[localWritePos] = buffer.getReadPointer(ch)[i] + echo;
            buffer.getWritePointer(ch)[i] = euclideanPattern[localStep] ? echo : 0.0f;
        }

        if (++localWritePos >= bufferSize) localWritePos = 0;
        if (++localCount >= delaySamples) {
            localCount = 0;
            localStep = (localStep + 1) % patternSize;
        }
    }

    euclideanStep        = localStep;
    euclideanSampleCount = localCount;
    writePosition        = localWritePos;
}

void PrFinalMUSAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages) {

    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels  = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();
    // In case we have more outputs than inputs, this code clears any output
    // channels that didn't contain input data, (because these aren't
    // guaranteed to be empty - they may contain garbage).
    // This is here to avoid people getting screaming feedback
    // when they first compile a plugin, but obviously you don't need to keep
    // this code if your algorithm always overwrites all the output channels.
    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear (i, 0, buffer.getNumSamples());
    // This is the place where you'd normally do the guts of your plugin's
    // audio processing...
    
    // === DELAY ===
    float delayMs = *apvts.getRawParameterValue("delayTime");
    float volume  = *apvts.getRawParameterValue("volume");
    float dry = *apvts.getRawParameterValue("dry");
    float wet = *apvts.getRawParameterValue("wet");
    auto* modeParam = apvts.getParameter("delayMode");
    juce::String delayMode = modeParam -> getCurrentValueAsText();
    bool tempoSync = *apvts.getRawParameterValue("tempoSync") > 0.5f;

    if (tempoSync) {
        // Multiplicadores de negra (quarter note = 1.0)
        auto* param = apvts.getParameter("subdivision");
        juce::String subdivision = param -> getCurrentValueAsText();
        auto* playHead = getPlayHead();
        double bpm = 120.0;
        if (playHead != nullptr) {
            if (auto pos = playHead -> getPosition()) {
                if (auto b = pos -> getBpm()) {
                    bpm = *b;
                }
            }
        }
        float quarterNoteMs = (float)(60000.0 / bpm);
        delayMs = quarterNoteMs * mapa[subdivision];
        apvts.getParameter("delayTime") -> setValueNotifyingHost(
            apvts.getParameterRange("delayTime").convertTo0to1(delayMs)
        );
    }

    int delaySamples = juce::jlimit(1, captureBuffer.getNumSamples() - 1, (int)(getSampleRate() * delayMs / 1000.0f));
    int numSamples = buffer.getNumSamples();

    // Save dry signal
    juce::AudioBuffer<float> dryBuffer(totalNumInputChannels, numSamples);
    for (int ch = 0; ch < totalNumInputChannels; ++ch)
        dryBuffer.copyFrom(ch, 0, buffer, ch, 0, numSamples);

    if (delayMode == "Reverse") {
        processReverseDelay(buffer, delaySamples, numSamples, totalNumInputChannels, volume);
    } else if (delayMode == "Ping Pong") {
        processPingPongDelay(buffer, delaySamples, numSamples, volume);
    } else if (delayMode == "Euclidean") {
        int pulses = (int)*apvts.getRawParameterValue("euclideanPulses");
        int steps  = (int)*apvts.getRawParameterValue("euclideanSteps");
        pulses = juce::jmin(pulses, steps);
        // Regenerate pattern only when it changes
        if ((int)euclideanPattern.size() != steps ||
            std::count(euclideanPattern.begin(), euclideanPattern.end(), true) != pulses)
        {
            euclideanPattern = generateEuclidean(pulses, steps);
            euclideanStep = 0; euclideanSampleCount = 0;
        }
        processEuclideanDelay(buffer, delaySamples, numSamples, totalNumInputChannels, volume);
    } else {
        processNormalDelay(buffer, delaySamples, numSamples, totalNumInputChannels, volume);
    }

    // Blend dry + wet
    for (int ch = 0; ch < totalNumInputChannels; ++ch) {
        buffer.applyGain(ch, 0, numSamples, wet);
        buffer.addFrom(ch, 0, dryBuffer, ch, 0, numSamples, dry);
    }
}

//==============================================================================
bool PrFinalMUSAudioProcessor::hasEditor() const {
    return true; // (change this to false if you choose to not supply an editor)
}

juce::AudioProcessorEditor* PrFinalMUSAudioProcessor::createEditor() {
    return new PrFinalMUSAudioProcessorEditor (*this);
}

//==============================================================================
void PrFinalMUSAudioProcessor::getStateInformation (juce::MemoryBlock& destData) {
    // You should use this method to store your parameters in the memory block.
    // You could do that either as raw data, or use the XML or ValueTree classes
    // as intermediaries to make it easy to save and load complex data.
    const auto state = apvts.copyState();
    const auto xml (state.createXml());
    copyXmlToBinary(*xml, destData);
}

void PrFinalMUSAudioProcessor::setStateInformation (const void* data, int sizeInBytes) {
    // You should use this method to restore your parameters from this memory block,
    // whose contents will have been created by the getStateInformation() call.
    const auto xmlState = getXmlFromBinary(data, sizeInBytes);
    if (xmlState == nullptr) {
        return;
    }
    const auto newTree = juce::ValueTree::fromXml(*xmlState);
    apvts.replaceState(newTree);
}

//==============================================================================
// This creates new instances of the plugin..
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() {
    return new PrFinalMUSAudioProcessor();
}
