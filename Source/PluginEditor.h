#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class GuitarInterfaceProAudioProcessorEditor final : public juce::AudioProcessorEditor
{
public:
    explicit GuitarInterfaceProAudioProcessorEditor (GuitarInterfaceProAudioProcessor&);
    ~GuitarInterfaceProAudioProcessorEditor() override = default;
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    GuitarInterfaceProAudioProcessor& processor;
    juce::Label heading, subtitle;
    std::array<juce::Slider, 8> sliders;
    std::array<juce::Label, 8> labels;
    std::array<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>, 8> attachments;
    const std::array<const char*, 8> ids { "input", "gate", "hpf", "body", "presence", "lowpass", "comp", "output" };
    const std::array<const char*, 8> names { "INPUT", "GATE", "LOW CUT", "BODY", "PRESENCE", "HIGH CUT", "COMP", "OUTPUT" };
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (GuitarInterfaceProAudioProcessorEditor)
};
