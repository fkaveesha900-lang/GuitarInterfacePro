#include "PluginProcessor.h"
#include "PluginEditor.h"

namespace
{
    constexpr float pi = juce::MathConstants<float>::pi;
    float dbToGain (float db) { return juce::Decibels::decibelsToGain (db); }
    float smoothCoeff (float ms, double sr) { return std::exp (-1.0f / (0.001f * ms * (float) sr)); }
}

juce::AudioProcessorValueTreeState::ParameterLayout GuitarInterfaceProAudioProcessor::createParameterLayout()
{
    using APF = juce::AudioParameterFloat;
    using R = juce::NormalisableRange<float>;
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> p;
    auto add = [&p](const char* id, const char* name, float lo, float hi, float def, float step = 0.1f)
    {
        p.push_back (std::make_unique<APF> (juce::ParameterID { id, 1 }, name, R (lo, hi, step), def));
    };
    add ("input", "Input", -18.0f, 24.0f, 6.0f);
    add ("gate", "Gate", -80.0f, -30.0f, -60.0f);
    add ("hpf", "Low Cut", 40.0f, 180.0f, 75.0f, 1.0f);
    add ("body", "Body", -9.0f, 9.0f, 2.0f);
    add ("presence", "Presence", -9.0f, 9.0f, 1.5f);
    add ("lowpass", "High Cut", 5000.0f, 18000.0f, 12500.0f, 10.0f);
    add ("comp", "Compression", 0.0f, 12.0f, 3.0f);
    add ("output", "Output", -18.0f, 12.0f, -1.0f);
    return { p.begin(), p.end() };
}

GuitarInterfaceProAudioProcessor::GuitarInterfaceProAudioProcessor()
    : AudioProcessor (BusesProperties().withInput ("Input", juce::AudioChannelSet::stereo(), true)
                                      .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      parameters (*this, nullptr, "PARAMETERS", createParameterLayout())
{
}

bool GuitarInterfaceProAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto in = layouts.getMainInputChannelSet();
    const auto out = layouts.getMainOutputChannelSet();
    return (in == juce::AudioChannelSet::mono() || in == juce::AudioChannelSet::stereo())
        && out == in;
}

void GuitarInterfaceProAudioProcessor::prepareToPlay (double sr, int)
{
    currentSampleRate = sr;
    juce::dsp::ProcessSpec spec { sr, 2048, 1 };
    for (auto* f : { &highPassL, &highPassR, &lowPassL, &lowPassR,
                     &lowShelfL, &lowShelfR, &bodyPeakL, &bodyPeakR, &presenceL, &presenceR })
        f->prepare (spec);

    const auto hp = parameters.getRawParameterValue ("hpf")->load();
    const auto lp = parameters.getRawParameterValue ("lowpass")->load();
    const auto body = parameters.getRawParameterValue ("body")->load();
    const auto pres = parameters.getRawParameterValue ("presence")->load();
    hpCoeffs = juce::dsp::IIR::Coefficients<float>::makeHighPass (sr, hp);
    lpCoeffs = juce::dsp::IIR::Coefficients<float>::makeLowPass (sr, lp);
    bodyCoeffs = juce::dsp::IIR::Coefficients<float>::makePeakFilter (sr, 260.0, 0.8, dbToGain (body));
    presenceCoeffs = juce::dsp::IIR::Coefficients<float>::makePeakFilter (sr, 3200.0, 0.9, dbToGain (pres));
    for (auto* f : { &highPassL, &highPassR }) f->coefficients = hpCoeffs;
    for (auto* f : { &lowPassL, &lowPassR }) f->coefficients = lpCoeffs;
    for (auto* f : { &bodyPeakL, &bodyPeakR }) f->coefficients = bodyCoeffs;
    for (auto* f : { &presenceL, &presenceR }) f->coefficients = presenceCoeffs;
    gateEnvelopeL = gateEnvelopeR = compEnvelopeL = compEnvelopeR = 0.0f;
}

void GuitarInterfaceProAudioProcessor::releaseResources() {}

void GuitarInterfaceProAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    const int channels = juce::jmin (2, getTotalNumInputChannels());
    const int n = buffer.getNumSamples();

    const float inGain = dbToGain (parameters.getRawParameterValue ("input")->load());
    const float gateDb = parameters.getRawParameterValue ("gate")->load();
    const float gateThreshold = dbToGain (gateDb);
    const float bodyDb = parameters.getRawParameterValue ("body")->load();
    const float presDb = parameters.getRawParameterValue ("presence")->load();
    const float compAmount = parameters.getRawParameterValue ("comp")->load();
    const float outGain = dbToGain (parameters.getRawParameterValue ("output")->load());
    const float hp = parameters.getRawParameterValue ("hpf")->load();
    const float lp = parameters.getRawParameterValue ("lowpass")->load();

    // Update filter coefficients once per audio block, not per sample.
    hpCoeffs = juce::dsp::IIR::Coefficients<float>::makeHighPass (currentSampleRate, hp);
    lpCoeffs = juce::dsp::IIR::Coefficients<float>::makeLowPass (currentSampleRate, lp);
    bodyCoeffs = juce::dsp::IIR::Coefficients<float>::makePeakFilter (currentSampleRate, 260.0, 0.8, dbToGain (bodyDb));
    presenceCoeffs = juce::dsp::IIR::Coefficients<float>::makePeakFilter (currentSampleRate, 3200.0, 0.9, dbToGain (presDb));
    for (auto* f : { &highPassL, &highPassR }) f->coefficients = hpCoeffs;
    for (auto* f : { &lowPassL, &lowPassR }) f->coefficients = lpCoeffs;
    for (auto* f : { &bodyPeakL, &bodyPeakR }) f->coefficients = bodyCoeffs;
    for (auto* f : { &presenceL, &presenceR }) f->coefficients = presenceCoeffs;

    const float gateAttack = std::exp (-1.0f / (0.003f * (float) currentSampleRate));
    const float gateRelease = std::exp (-1.0f / (0.090f * (float) currentSampleRate));
    const float compAttack = std::exp (-1.0f / (0.010f * (float) currentSampleRate));
    const float compRelease = std::exp (-1.0f / (0.120f * (float) currentSampleRate));

    for (int ch = 0; ch < channels; ++ch)
    {
        auto* x = buffer.getWritePointer (ch);
        float& gateEnv = (ch == 0 ? gateEnvelopeL : gateEnvelopeR);
        float& compEnv = (ch == 0 ? compEnvelopeL : compEnvelopeR);
        auto& hpF = (ch == 0 ? highPassL : highPassR);
        auto& lpF = (ch == 0 ? lowPassL : lowPassR);
        auto& bodyF = (ch == 0 ? bodyPeakL : bodyPeakR);
        auto& presF = (ch == 0 ? presenceL : presenceR);

        for (int i = 0; i < n; ++i)
        {
            float s = x[i] * inGain;
            const float level = std::abs (s);
            const float gateC = (level > gateEnv ? gateAttack : gateRelease);
            gateEnv = gateC * gateEnv + (1.0f - gateC) * level;
            const float gateGain = juce::jlimit (0.0f, 1.0f, (gateEnv - gateThreshold * 0.55f) / (gateThreshold * 1.2f));
            s *= gateGain;

            s = hpF.processSample (s);
            s = bodyF.processSample (s);
            s = presF.processSample (s);
            s = lpF.processSample (s);

            const float absS = std::abs (s);
            const float cc = absS > compEnv ? compAttack : compRelease;
            compEnv = cc * compEnv + (1.0f - cc) * absS;
            const float threshold = dbToGain (-18.0f);
            const float ratio = 1.0f + compAmount / 3.0f;
            float compGain = 1.0f;
            if (compEnv > threshold)
                compGain = std::pow (threshold / juce::jmax (compEnv, 1.0e-6f), 1.0f - 1.0f / ratio);
            x[i] = s * compGain * outGain;
        }
    }
    for (int ch = channels; ch < getTotalNumOutputChannels(); ++ch)
        buffer.clear (ch, 0, n);
}

juce::AudioProcessorEditor* GuitarInterfaceProAudioProcessor::createEditor()
{
    return new GuitarInterfaceProAudioProcessorEditor (*this);
}

void GuitarInterfaceProAudioProcessor::getStateInformation (juce::MemoryBlock& dest)
{
    auto state = parameters.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, dest);
}

void GuitarInterfaceProAudioProcessor::setStateInformation (const void* data, int size)
{
    std::unique_ptr<juce::XmlElement> xml (getXmlFromBinary (data, size));
    if (xml && xml->hasTagName (parameters.state.getType()))
        parameters.replaceState (juce::ValueTree::fromXml (*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new GuitarInterfaceProAudioProcessor();
}
