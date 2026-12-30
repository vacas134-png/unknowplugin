#pragma once
#include "PluginProcessor.h"

class UnknowPluginAudioProcessorEditor : public juce::AudioProcessorEditor,
                                         private juce::Timer
{
public:
    explicit UnknowPluginAudioProcessorEditor (UnknowPluginAudioProcessor&);
    ~UnknowPluginAudioProcessorEditor() override = default;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;

    UnknowPluginAudioProcessor& audioProcessor;

    juce::Slider driveSlider, toneSlider, spaceSlider, glueSlider, widthSlider, ceilingSlider;
    juce::Slider energySlider;

    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>
        driveAtt, toneAtt, spaceAtt, glueAtt, widthAtt, ceilingAtt, energyAtt;

    float meterL = 0.0f;
    float meterR = 0.0f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (UnknowPluginAudioProcessorEditor)
};
