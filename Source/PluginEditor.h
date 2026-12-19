#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class SpongeVoxAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit SpongeVoxAudioProcessorEditor(SpongeVoxAudioProcessor&);
    void paint(juce::Graphics&) override;
    void resized() override;
private:
    SpongeVoxAudioProcessor& audio;
    juce::Label title, subtitle, mascot, status;
    juce::Slider tune, lowcut, comp, sat, space, delay, width, mix, input, output;
    juce::Label labels[10];
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> attach[10];
    juce::TextButton presets[5];
    void styleSlider(juce::Slider&, int);
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SpongeVoxAudioProcessorEditor)
};
