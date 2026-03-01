#include "PluginProcessor.h"

#include "PluginEditor.h"

Audo2MidiAudioProcessor::Audo2MidiAudioProcessor()
    : AudioProcessor(BusesProperties()
                         .withInput("Input", juce::AudioChannelSet::stereo(), true)
                         .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      state(*this, nullptr, "PARAMETERS", createParameterLayout())
{
}

void Audo2MidiAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    juce::ignoreUnused(samplesPerBlock);
    beatTriggerEngine.prepare(sampleRate);
}

void Audo2MidiAudioProcessor::releaseResources()
{
    beatTriggerEngine.reset();
}

bool Audo2MidiAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    const auto inputSet = layouts.getMainInputChannelSet();
    const auto outputSet = layouts.getMainOutputChannelSet();

    if (inputSet != juce::AudioChannelSet::mono()
        && inputSet != juce::AudioChannelSet::stereo())
    {
        return false;
    }

    return outputSet == inputSet;
}

void Audo2MidiAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;

    for (auto channel = getTotalNumInputChannels(); channel < getTotalNumOutputChannels(); ++channel)
    {
        buffer.clear(channel, 0, buffer.getNumSamples());
    }

    beatTriggerEngine.process(buffer, midiMessages, getCurrentSettings());

    // This plugin is intended to emit MIDI; audio is only used for analysis in the first milestone.
    buffer.clear();
}

juce::AudioProcessorEditor* Audo2MidiAudioProcessor::createEditor()
{
    return new Audo2MidiAudioProcessorEditor(*this);
}

bool Audo2MidiAudioProcessor::hasEditor() const
{
    return true;
}

const juce::String Audo2MidiAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool Audo2MidiAudioProcessor::acceptsMidi() const
{
    return false;
}

bool Audo2MidiAudioProcessor::producesMidi() const
{
    return true;
}

bool Audo2MidiAudioProcessor::isMidiEffect() const
{
    return false;
}

double Audo2MidiAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int Audo2MidiAudioProcessor::getNumPrograms()
{
    return 1;
}

int Audo2MidiAudioProcessor::getCurrentProgram()
{
    return 0;
}

void Audo2MidiAudioProcessor::setCurrentProgram(int index)
{
    juce::ignoreUnused(index);
}

const juce::String Audo2MidiAudioProcessor::getProgramName(int index)
{
    juce::ignoreUnused(index);
    return {};
}

void Audo2MidiAudioProcessor::changeProgramName(int index, const juce::String& newName)
{
    juce::ignoreUnused(index, newName);
}

void Audo2MidiAudioProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    if (const auto xml = state.copyState().createXml())
    {
        copyXmlToBinary(*xml, destData);
    }
}

void Audo2MidiAudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    if (const auto xml = getXmlFromBinary(data, sizeInBytes))
    {
        const auto newTree = juce::ValueTree::fromXml(*xml);

        if (newTree.isValid())
        {
            state.replaceState(newTree);
        }
    }
}

juce::AudioProcessorValueTreeState& Audo2MidiAudioProcessor::getValueTreeState()
{
    return state;
}

juce::AudioProcessorValueTreeState::ParameterLayout Audo2MidiAudioProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> parameters;
    parameters.push_back(std::make_unique<juce::AudioParameterFloat>("thresholdDb",
                                                                     "Threshold",
                                                                     juce::NormalisableRange<float>(-48.0f, -3.0f, 0.1f),
                                                                     -18.0f));
    parameters.push_back(std::make_unique<juce::AudioParameterFloat>("minRetriggerMs",
                                                                     "Retrigger",
                                                                     juce::NormalisableRange<float>(20.0f, 300.0f, 1.0f),
                                                                     80.0f));
    parameters.push_back(std::make_unique<juce::AudioParameterFloat>("gateMs",
                                                                     "Gate",
                                                                     juce::NormalisableRange<float>(5.0f, 250.0f, 1.0f),
                                                                     40.0f));
    parameters.push_back(std::make_unique<juce::AudioParameterFloat>("velocityScale",
                                                                     "Velocity",
                                                                     juce::NormalisableRange<float>(0.25f, 2.0f, 0.01f),
                                                                     1.0f));
    parameters.push_back(std::make_unique<juce::AudioParameterInt>("noteNumber",
                                                                   "Note",
                                                                   0,
                                                                   127,
                                                                   36));
    return { parameters.begin(), parameters.end() };
}

BeatTriggerEngine::Settings Audo2MidiAudioProcessor::getCurrentSettings() const
{
    BeatTriggerEngine::Settings settings;
    settings.thresholdDb = state.getRawParameterValue("thresholdDb")->load();
    settings.minRetriggerMs = state.getRawParameterValue("minRetriggerMs")->load();
    settings.gateMs = state.getRawParameterValue("gateMs")->load();
    settings.velocityScale = state.getRawParameterValue("velocityScale")->load();
    settings.noteNumber = juce::roundToInt(state.getRawParameterValue("noteNumber")->load());
    return settings;
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new Audo2MidiAudioProcessor();
}
