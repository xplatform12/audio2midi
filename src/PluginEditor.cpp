#include "PluginEditor.h"

Audo2MidiAudioProcessorEditor::Audo2MidiAudioProcessorEditor(Audo2MidiAudioProcessor& processor)
    : AudioProcessorEditor(&processor), audioProcessor(processor)
{
    titleLabel.setText("Audo2Midi", juce::dontSendNotification);
    titleLabel.setFont(titleLabel.getFont().withHeight(22.0f).boldened());
    titleLabel.setJustificationType(juce::Justification::centredLeft);
    addAndMakeVisible(titleLabel);

    infoLabel.setText("Route audio into the plugin input, then tune the trigger controls to emit MIDI beats.",
                      juce::dontSendNotification);
    infoLabel.setJustificationType(juce::Justification::centredLeft);
    infoLabel.setMinimumHorizontalScale(0.8f);
    addAndMakeVisible(infoLabel);

    configureSlider(thresholdSlider, thresholdLabel, "Threshold (dB)");
    configureSlider(retriggerSlider, retriggerLabel, "Retrigger (ms)");
    configureSlider(gateSlider, gateLabel, "Gate (ms)");
    configureSlider(velocitySlider, velocityLabel, "Velocity");
    configureSlider(noteSlider, noteLabel, "Note");
    noteSlider.setRange(0.0, 127.0, 1.0);

    auto& valueTreeState = audioProcessor.getValueTreeState();
    thresholdAttachment = std::make_unique<SliderAttachment>(valueTreeState, "thresholdDb", thresholdSlider);
    retriggerAttachment = std::make_unique<SliderAttachment>(valueTreeState, "minRetriggerMs", retriggerSlider);
    gateAttachment = std::make_unique<SliderAttachment>(valueTreeState, "gateMs", gateSlider);
    velocityAttachment = std::make_unique<SliderAttachment>(valueTreeState, "velocityScale", velocitySlider);
    noteAttachment = std::make_unique<SliderAttachment>(valueTreeState, "noteNumber", noteSlider);

    setSize(540, 260);
}

void Audo2MidiAudioProcessorEditor::paint(juce::Graphics& graphics)
{
    graphics.fillAll(juce::Colour(0xff11161d));

    graphics.setColour(juce::Colour(0xff2b394a));
    graphics.fillRoundedRectangle(getLocalBounds().toFloat().reduced(10.0f), 10.0f);

    graphics.setColour(juce::Colour(0xff87b4ff));
    graphics.drawRoundedRectangle(getLocalBounds().toFloat().reduced(10.0f), 10.0f, 1.5f);
}

void Audo2MidiAudioProcessorEditor::resized()
{
    auto bounds = getLocalBounds().reduced(24);
    auto header = bounds.removeFromTop(52);

    titleLabel.setBounds(header.removeFromTop(24));
    infoLabel.setBounds(header);

    const auto labelWidth = 150;
    const auto rowHeight = 32;
    const auto rowGap = 8;

    auto layoutRow = [&](juce::Label& label, juce::Slider& slider)
    {
        auto row = bounds.removeFromTop(rowHeight);
        label.setBounds(row.removeFromLeft(labelWidth));
        slider.setBounds(row);
        bounds.removeFromTop(rowGap);
    };

    layoutRow(thresholdLabel, thresholdSlider);
    layoutRow(retriggerLabel, retriggerSlider);
    layoutRow(gateLabel, gateSlider);
    layoutRow(velocityLabel, velocitySlider);
    layoutRow(noteLabel, noteSlider);
}

void Audo2MidiAudioProcessorEditor::configureSlider(juce::Slider& slider,
                                                    juce::Label& label,
                                                    const juce::String& text)
{
    label.setText(text, juce::dontSendNotification);
    label.setJustificationType(juce::Justification::centredLeft);
    addAndMakeVisible(label);

    slider.setSliderStyle(juce::Slider::LinearHorizontal);
    slider.setTextBoxStyle(juce::Slider::TextBoxRight, false, 80, 24);
    addAndMakeVisible(slider);
}
