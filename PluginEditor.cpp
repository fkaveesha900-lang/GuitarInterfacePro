#include "PluginEditor.h"

GuitarInterfaceProAudioProcessorEditor::GuitarInterfaceProAudioProcessorEditor (GuitarInterfaceProAudioProcessor& p)
    : AudioProcessorEditor (&p), processor (p)
{
    setSize (720, 390);
    heading.setText ("GUITAR INTERFACE PRO", juce::dontSendNotification);
    heading.setFont (juce::Font (juce::FontOptions (25.0f, juce::Font::bold)));
    heading.setColour (juce::Label::textColourId, juce::Colour (0xfff1f3f5));
    addAndMakeVisible (heading);
    subtitle.setText ("INPUT CONDITIONER  •  STG-003 / SINGLE-COIL STARTING PRESET", juce::dontSendNotification);
    subtitle.setFont (juce::Font (juce::FontOptions (11.0f)));
    subtitle.setColour (juce::Label::textColourId, juce::Colour (0xff9da8b5));
    addAndMakeVisible (subtitle);

    for (size_t i = 0; i < sliders.size(); ++i)
    {
        auto& s = sliders[i];
        s.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
        s.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 76, 22);
        s.setColour (juce::Slider::rotarySliderFillColourId, juce::Colour (0xff48c7a5));
        s.setColour (juce::Slider::thumbColourId, juce::Colour (0xfff0f3f6));
        s.setColour (juce::Slider::textBoxTextColourId, juce::Colour (0xffe5e9ef));
        s.setColour (juce::Slider::textBoxBackgroundColourId, juce::Colour (0xff202833));
        labels[i].setText (names[i], juce::dontSendNotification);
        labels[i].setJustificationType (juce::Justification::centred);
        labels[i].setFont (juce::Font (juce::FontOptions (10.5f, juce::Font::bold)));
        labels[i].setColour (juce::Label::textColourId, juce::Colour (0xffb9c3ce));
        addAndMakeVisible (labels[i]);
        addAndMakeVisible (s);
        attachments[i] = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (processor.parameters, ids[i], s);
    }
}

void GuitarInterfaceProAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colour (0xff111820));
    g.setColour (juce::Colour (0xff1b2732));
    g.fillRoundedRectangle (juce::Rectangle<float> (18.0f, 82.0f, 684.0f, 276.0f), 12.0f);
    g.setColour (juce::Colour (0xff48c7a5));
    g.fillRoundedRectangle (juce::Rectangle<float> (18.0f, 18.0f, 5.0f, 48.0f), 2.0f);
}

void GuitarInterfaceProAudioProcessorEditor::resized()
{
    heading.setBounds (36, 17, 500, 30);
    subtitle.setBounds (37, 47, 600, 20);
    const int left = 30, top = 98, cellW = 82, gap = 4;
    for (size_t i = 0; i < sliders.size(); ++i)
    {
        const int x = left + (int) i * (cellW + gap);
        labels[i].setBounds (x, top, cellW, 22);
        sliders[i].setBounds (x, top + 20, cellW, 210);
    }
}
