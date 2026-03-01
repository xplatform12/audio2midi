#include "BeatTriggerEngine.h"

#include <cmath>

void BeatTriggerEngine::prepare(double newSampleRate)
{
    sampleRate = newSampleRate > 0.0 ? newSampleRate : 44100.0;
    reset();
}

void BeatTriggerEngine::reset()
{
    envelope = 0.0f;
    wasAboveThreshold = false;
    noteActive = false;
    retriggerSamplesRemaining = 0;
    noteOffSamplesRemaining = 0;
    activeNoteNumber = 36;
}

void BeatTriggerEngine::process(const juce::AudioBuffer<float>& audioBuffer,
                                juce::MidiBuffer& midiBuffer,
                                const Settings& settings)
{
    const auto channelCount = audioBuffer.getNumChannels();
    const auto sampleCount = audioBuffer.getNumSamples();

    if (channelCount <= 0 || sampleCount <= 0)
    {
        return;
    }

    const auto thresholdLinear = juce::Decibels::decibelsToGain(settings.thresholdDb);
    const auto minRetriggerSamples = juce::jmax(1, juce::roundToInt(sampleRate * settings.minRetriggerMs / 1000.0));
    const auto gateSamples = juce::jmax(1, juce::roundToInt(sampleRate * settings.gateMs / 1000.0));

    for (int sampleIndex = 0; sampleIndex < sampleCount; ++sampleIndex)
    {
        if (noteActive && noteOffSamplesRemaining <= 0)
        {
            midiBuffer.addEvent(juce::MidiMessage::noteOff(1, activeNoteNumber), sampleIndex);
            noteActive = false;
        }

        float level = 0.0f;

        for (int channel = 0; channel < channelCount; ++channel)
        {
            level += std::abs(audioBuffer.getSample(channel, sampleIndex));
        }

        level /= static_cast<float>(channelCount);

        envelope = (0.85f * envelope) + (0.15f * level);

        const auto isAboveThreshold = envelope >= thresholdLinear;
        const auto crossedUpward = isAboveThreshold && !wasAboveThreshold;

        if (crossedUpward && retriggerSamplesRemaining <= 0)
        {
            if (noteActive)
            {
                midiBuffer.addEvent(juce::MidiMessage::noteOff(1, activeNoteNumber), sampleIndex);
                noteActive = false;
            }

            activeNoteNumber = juce::jlimit(0, 127, settings.noteNumber);
            midiBuffer.addEvent(juce::MidiMessage::noteOn(1,
                                                          activeNoteNumber,
                                                          computeVelocity(envelope, thresholdLinear, settings.velocityScale)),
                                sampleIndex);

            noteActive = true;
            noteOffSamplesRemaining = gateSamples;
            retriggerSamplesRemaining = minRetriggerSamples;
        }

        wasAboveThreshold = isAboveThreshold;

        if (retriggerSamplesRemaining > 0)
        {
            --retriggerSamplesRemaining;
        }

        if (noteActive)
        {
            --noteOffSamplesRemaining;
        }
    }
}

juce::uint8 BeatTriggerEngine::computeVelocity(float envelopeValue,
                                               float thresholdLinear,
                                               float velocityScale) const
{
    const auto safeThreshold = juce::jlimit(0.0001f, 0.9999f, thresholdLinear);
    const auto normalized = juce::jlimit(0.0f,
                                         1.0f,
                                         (envelopeValue - safeThreshold) / (1.0f - safeThreshold));
    const auto scaled = juce::jlimit(0.0f, 1.0f, normalized * juce::jmax(0.1f, velocityScale));
    return static_cast<juce::uint8>(juce::jlimit(1, 127, 24 + juce::roundToInt(scaled * 103.0f)));
}
