#pragma once

#include <JuceHeader.h>

class BeatTriggerEngine
{
public:
    struct Settings
    {
        float thresholdDb = -18.0f;
        float minRetriggerMs = 80.0f;
        float gateMs = 40.0f;
        float velocityScale = 1.0f;
        int noteNumber = 36;
    };

    void prepare(double newSampleRate);
    void reset();

    void process(const juce::AudioBuffer<float>& audioBuffer,
                 juce::MidiBuffer& midiBuffer,
                 const Settings& settings);

private:
    juce::uint8 computeVelocity(float envelopeValue,
                                float thresholdLinear,
                                float velocityScale) const;

    double sampleRate = 44100.0;
    float envelope = 0.0f;
    bool wasAboveThreshold = false;
    bool noteActive = false;
    int retriggerSamplesRemaining = 0;
    int noteOffSamplesRemaining = 0;
    int activeNoteNumber = 36;
};
