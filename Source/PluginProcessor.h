#pragma once
#include <JuceHeader.h>

class SpongeVoxAudioProcessor : public juce::AudioProcessor
{
public:
    SpongeVoxAudioProcessor();
    ~SpongeVoxAudioProcessor() override = default;
    void prepareToPlay (double, int) override;
    void releaseResources() override;
    bool isBusesLayoutSupported (const BusesLayout&) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return "SPONGE VOX"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    double getTailLengthSeconds() const override { return 1.0; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}
    void getStateInformation (juce::MemoryBlock&) override;
    void setStateInformation (const void*, int) override;

    juce::AudioProcessorValueTreeState parameters;
    void applyPreset (int presetIndex);
private:
    juce::dsp::StateVariableTPTFilter<float> hpL, hpR;
    juce::dsp::Compressor<float> comp;
    juce::dsp::WaveShaper<float> shaper;
    juce::dsp::DelayLine<float, juce::dsp::DelayLineInterpolationTypes::Linear> delayL { 192000 }, delayR { 192000 };
    juce::dsp::Reverb reverb;
    juce::dsp::ProcessSpec spec {};
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SpongeVoxAudioProcessor)
};
