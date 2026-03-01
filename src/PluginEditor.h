#pragma once

#include <JuceHeader.h>

#include "PluginProcessor.h"

class Audo2MidiAudioProcessorEditor final : public juce::AudioProcessorEditor
{
public:
    explicit Audo2MidiAudioProcessorEditor(Audo2MidiAudioProcessor&);
    ~Audo2MidiAudioProcessorEditor() override = default;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    void configureSlider(juce::Slider& slider, juce::Label& label, const juce::String& text);

    Audo2MidiAudioProcessor& audioProcessor;

    juce::Label titleLabel;
    juce::Label infoLabel;

    juce::Label thresholdLabel;
    juce::Label retriggerLabel;
    juce::Label gateLabel;
    juce::Label velocityLabel;
    juce::Label noteLabel;

    juce::Slider thresholdSlider;
    juce::Slider retriggerSlider;
    juce::Slider gateSlider;
    juce::Slider velocitySlider;
    juce::Slider noteSlider;

    using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;

    std::unique_ptr<SliderAttachment> thresholdAttachment;
    std::unique_ptr<SliderAttachment> retriggerAttachment;
    std::unique_ptr<SliderAttachment> gateAttachment;
    std::unique_ptr<SliderAttachment> velocityAttachment;
    std::unique_ptr<SliderAttachment> noteAttachment;
};
