#include "PluginProcessor.h"
#include "PluginEditor.h"

UnknowPluginAudioProcessor::UnknowPluginAudioProcessor()
    : AudioProcessor (BusesProperties()
                      .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                      .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "PARAMETERS", createParameterLayout())
{
}

juce::AudioProcessorValueTreeState::ParameterLayout UnknowPluginAudioProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    params.push_back (std::make_unique<juce::AudioParameterFloat> ("drive",   "DRIVE",   0.0f, 100.0f, 25.0f));
    params.push_back (std::make_unique<juce::AudioParameterFloat> ("tone",    "TONE",   -12.0f, 12.0f,  0.0f));
    params.push_back (std::make_unique<juce::AudioParameterFloat> ("space",   "SPACE",   0.0f, 100.0f, 20.0f));
    params.push_back (std::make_unique<juce::AudioParameterFloat> ("glue",    "GLUE",    0.0f, 100.0f, 30.0f));
    params.push_back (std::make_unique<juce::AudioParameterFloat> ("width",   "WIDTH",   0.0f, 200.0f, 100.0f));
    params.push_back (std::make_unique<juce::AudioParameterFloat> ("ceiling", "CEILING", -12.0f, -0.1f, -1.0f));

    params.push_back (std::make_unique<juce::AudioParameterFloat> ("energy",  "ENERGY",  0.0f, 100.0f, 50.0f));

    params.push_back (std::make_unique<juce::AudioParameterChoice> ("vocalPreset", "VOCAL PRESET",
        juce::StringArray { "Off / Custom", "Toronto Warm", "Astro Flame", "Detroit Punch", "R&B Silky", "Radio Clean" }, 0));
    params.push_back (std::make_unique<juce::AudioParameterBool> ("vocalChainOn", "VOCAL CHAIN", true));
    params.push_back (std::make_unique<juce::AudioParameterFloat> ("air",         "AIR",     0.0f, 100.0f, 35.0f));
    params.push_back (std::make_unique<juce::AudioParameterFloat> ("ducking",     "THROW DUCKING", 0.0f, 100.0f, 40.0f));

    return { params.begin(), params.end() };
}

void UnknowPluginAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    juce::dsp::ProcessSpec spec;
    spec.sampleRate = sampleRate;
    spec.maximumBlockSize = static_cast<juce::uint32> (samplesPerBlock);
    spec.numChannels = static_cast<juce::uint32> (getTotalNumOutputChannels());

    ceilingLimiter.prepare (spec);
    ceilingLimiter.setRelease (50.0f);
    inputTrim.prepare (spec);
}

bool UnknowPluginAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
     && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    return layouts.getMainOutputChannelSet() == layouts.getMainInputChannelSet();
}

void UnknowPluginAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;

    const float driveAmount  = *apvts.getRawParameterValue ("drive") / 100.0f;
    const float widthAmount  = *apvts.getRawParameterValue ("width") / 100.0f;
    const float ceilingDb    = *apvts.getRawParameterValue ("ceiling");
    const float energyFactor = *apvts.getRawParameterValue ("energy") / 100.0f;

    ceilingLimiter.setThreshold (ceilingDb);

    const float satGain = 1.0f + (driveAmount * 2.5f) + (energyFactor * 0.5f);
    for (int ch = 0; ch < buffer.getNumChannels(); ++ch)
    {
        auto* data = buffer.getWritePointer (ch);
        for (int i = 0; i < buffer.getNumSamples(); ++i)
            data[i] = std::tanh (data[i] * satGain);
    }

    if (buffer.getNumChannels() == 2)
    {
        auto* left  = buffer.getWritePointer (0);
        auto* right = buffer.getWritePointer (1);
        for (int i = 0; i < buffer.getNumSamples(); ++i)
        {
            const float mid  = 0.5f * (left[i] + right[i]);
            const float side = 0.5f * (left[i] - right[i]) * widthAmount;
            left[i]  = mid + side;
            right[i] = mid - side;
        }
    }

    juce::dsp::AudioBlock<float> block (buffer);
    juce::dsp::ProcessContextReplacing<float> context (block);
    ceilingLimiter.process (context);

    currentPeakL.store (buffer.getMagnitude (0, 0, buffer.getNumSamples()));
    if (buffer.getNumChannels() > 1)
        currentPeakR.store (buffer.getMagnitude (1, 0, buffer.getNumSamples()));
}

juce::AudioProcessorEditor* UnknowPluginAudioProcessor::createEditor()
{
    return new UnknowPluginAudioProcessorEditor (*this);
}

void UnknowPluginAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void UnknowPluginAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState (getXmlFromBinary (data, sizeInBytes));
    if (xmlState && xmlState->hasTagName (apvts.state.getType()))
        apvts.replaceState (juce::ValueTree::fromXml (*xmlState));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new UnknowPluginAudioProcessor();
}
