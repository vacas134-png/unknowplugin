#include "PluginEditor.h"

UnknowPluginAudioProcessorEditor::UnknowPluginAudioProcessorEditor (UnknowPluginAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    auto setupKnob = [this] (juce::Slider& s)
    {
        s.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
        s.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 60, 18);
        addAndMakeVisible (s);
    };

    setupKnob (driveSlider);
    setupKnob (toneSlider);
    setupKnob (spaceSlider);
    setupKnob (glueSlider);
    setupKnob (widthSlider);
    setupKnob (ceilingSlider);

    energySlider.setSliderStyle (juce::Slider::LinearHorizontal);
    energySlider.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    addAndMakeVisible (energySlider);

    driveAtt   = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (audioProcessor.apvts, "drive",   driveSlider);
    toneAtt    = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (audioProcessor.apvts, "tone",    toneSlider);
    spaceAtt   = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (audioProcessor.apvts, "space",   spaceSlider);
    glueAtt    = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (audioProcessor.apvts, "glue",    glueSlider);
    widthAtt   = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (audioProcessor.apvts, "width",   widthSlider);
    ceilingAtt = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (audioProcessor.apvts, "ceiling", ceilingSlider);
    energyAtt  = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (audioProcessor.apvts, "energy",  energySlider);

    setSize (900, 500);
    startTimerHz (30);
}

void UnknowPluginAudioProcessorEditor::timerCallback()
{
    meterL = juce::jlimit (0.0f, 1.0f, audioProcessor.currentPeakL.load());
    meterR = juce::jlimit (0.0f, 1.0f, audioProcessor.currentPeakR.load());
    repaint();
}

void UnknowPluginAudioProcessorEditor::paint (juce::Graphics& g)
{
    juce::ColourGradient bg (juce::Colour::fromRGB (14, 12, 28), 0, 0,
                             juce::Colour::fromRGB (35, 18, 60), getWidth(), getHeight(), false);
    g.setGradientFill (bg);
    g.fillAll();

    g.setColour (juce::Colour::fromRGB (120, 220, 255));
    g.setFont (juce::Font (26.0f, juce::Font::bold));
    g.drawText ("unknowplugin  |  BY UNKNOWMUSIC", 24, 16, 500, 32, juce::Justification::left);

    g.setColour (juce::Colour::fromRGB (180, 100, 255));
    g.fillRect (getWidth() - 56, 120 - (int)(meterL * 90), 14, (int)(meterL * 90));
    g.setColour (juce::Colour::fromRGB (80, 230, 255));
    g.fillRect (getWidth() - 36, 120 - (int)(meterR * 90), 14, (int)(meterR * 90));
}

void UnknowPluginAudioProcessorEditor::resized()
{
    const int knobSize = 110;
    const int y = 170;
    const int gap = 25;
    int x = 55;

    driveSlider.setBounds   (x, y, knobSize, knobSize); x += knobSize + gap;
    toneSlider.setBounds    (x, y, knobSize, knobSize); x += knobSize + gap;
    spaceSlider.setBounds   (x, y, knobSize, knobSize); x += knobSize + gap;
    glueSlider.setBounds    (x, y, knobSize, knobSize); x += knobSize + gap;
    widthSlider.setBounds   (x, y, knobSize, knobSize); x += knobSize + gap;
    ceilingSlider.setBounds (x, y, knobSize, knobSize);

    energySlider.setBounds (55, 340, getWidth() - 110, 30);
}
