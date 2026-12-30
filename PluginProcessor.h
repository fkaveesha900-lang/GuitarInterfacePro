#pragma once
#include <JuceHeader.h>

class GuitarInterfaceProAudioProcessor final : public juce::AudioProcessor
{
public:
    GuitarInterfaceProAudioProcessor();
    ~GuitarInterfaceProAudioProcessor() override = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double get tailLengthSeconds() const override { return 0.0; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}
    void getStateInformation (juce::MemoryBlock&) override;
    void setStateInformation (const void*, int) override;

    juce::AudioProcessorValueTreeState parameters;
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

private:
    juce::dsp::IIR::Filter<float> highPassL, highPassR, lowPassL, lowPassR;
    juce::dsp::IIR::Filter<float> lowShelfL, lowShelfR, bodyPeakL, bodyPeakR, presenceL, presenceR;
    juce::dsp::IIR::Coefficients<float>::Ptr hpCoeffs, lpCoeffs, lowCoeffs, bodyCoeffs, presenceCoeffs;
    double currentSampleRate = 44100.0;
    float gateEnvelopeL = 0.0f, gateEnvelopeR = 0.0f;
    float compEnvelopeL = 0.0f, compEnvelopeR = 0.0f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (GuitarInterfaceProAudioProcessor)
};
