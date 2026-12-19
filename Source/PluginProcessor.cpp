#include "PluginProcessor.h"
#include "PluginEditor.h"

static juce::AudioProcessorValueTreeState::ParameterLayout makeLayout()
{
    using P = juce::AudioParameterFloat;
    juce::AudioProcessorValueTreeState::ParameterLayout p;
    p.add(std::make_unique<P>("input", "Input", juce::NormalisableRange<float>(-18.f, 18.f, .1f), 0.f));
    p.add(std::make_unique<P>("tune", "Tune", juce::NormalisableRange<float>(0.f, 100.f, 1.f), 35.f));
    p.add(std::make_unique<P>("lowcut", "Low Cut", juce::NormalisableRange<float>(20.f, 300.f, 1.f), 80.f));
    p.add(std::make_unique<P>("comp", "Compression", juce::NormalisableRange<float>(0.f, 100.f, 1.f), 45.f));
    p.add(std::make_unique<P>("sat", "Saturation", juce::NormalisableRange<float>(0.f, 100.f, 1.f), 18.f));
    p.add(std::make_unique<P>("space", "Space", juce::NormalisableRange<float>(0.f, 100.f, 1.f), 18.f));
    p.add(std::make_unique<P>("delay", "Delay", juce::NormalisableRange<float>(0.f, 100.f, 1.f), 8.f));
    p.add(std::make_unique<P>("width", "Width", juce::NormalisableRange<float>(0.f, 150.f, 1.f), 100.f));
    p.add(std::make_unique<P>("mix", "Mix", juce::NormalisableRange<float>(0.f, 100.f, 1.f), 100.f));
    p.add(std::make_unique<P>("output", "Output", juce::NormalisableRange<float>(-18.f, 18.f, .1f), 0.f));
    return p;
}

SpongeVoxAudioProcessor::SpongeVoxAudioProcessor()
: AudioProcessor(BusesProperties().withInput("Input", juce::AudioChannelSet::stereo(), true)
                                  .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
  parameters(*this, nullptr, "SPONGEVOX", makeLayout())
{
}

void SpongeVoxAudioProcessor::prepareToPlay(double sr, int block)
{
    spec = { sr, (juce::uint32) block, (juce::uint32) getTotalNumOutputChannels() };
    hpL.prepare(spec); hpR.prepare(spec);
    hpL.setType(juce::dsp::StateVariableTPTFilterType::highpass);
    hpR.setType(juce::dsp::StateVariableTPTFilterType::highpass);
    comp.prepare(spec);
    shaper.prepare(spec);
    delayL.prepare(spec); delayR.prepare(spec);
    delayL.setMaximumDelayInSamples((int) (sr * 1.8));
    delayR.setMaximumDelayInSamples((int) (sr * 1.8));
    juce::dsp::Reverb::Parameters rp;
    rp.roomSize = 0.45f; rp.damping = 0.55f; rp.wetLevel = 0.0f; rp.dryLevel = 1.0f;
    reverb.setParameters(rp);
    comp.setRatio(3.0f);
    comp.setAttack(8.0f);
    comp.setRelease(90.0f);
}
void SpongeVoxAudioProcessor::releaseResources() {}
bool SpongeVoxAudioProcessor::isBusesLayoutSupported(const BusesLayout& l) const
{
    return l.getMainInputChannelSet() == l.getMainOutputChannelSet()
        && (l.getMainOutputChannelSet() == juce::AudioChannelSet::mono()
         || l.getMainOutputChannelSet() == juce::AudioChannelSet::stereo());
}

void SpongeVoxAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    const int n = buffer.getNumSamples();
    const int channels = buffer.getNumChannels();
    const float in = juce::Decibels::decibelsToGain(parameters.getRawParameterValue("input")->load());
    const float out = juce::Decibels::decibelsToGain(parameters.getRawParameterValue("output")->load());
    const float cut = parameters.getRawParameterValue("lowcut")->load();
    const float amount = parameters.getRawParameterValue("comp")->load() / 100.f;
    const float sat = parameters.getRawParameterValue("sat")->load() / 100.f;
    const float mix = parameters.getRawParameterValue("mix")->load() / 100.f;
    const float space = parameters.getRawParameterValue("space")->load() / 100.f;
    const float echo = parameters.getRawParameterValue("delay")->load() / 100.f;
    hpL.setCutoffFrequency(cut); hpR.setCutoffFrequency(cut);
    comp.setThreshold(-8.f - amount * 18.f);
    comp.setRatio(2.f + amount * 5.f);
    juce::AudioBuffer<float> dryBuffer;
    dryBuffer.makeCopyOf(buffer, true);
    auto* l = buffer.getWritePointer(0);
    auto* r = channels > 1 ? buffer.getWritePointer(1) : nullptr;
    for (int i=0;i<n;++i) {
        const float dryL = l[i] * in;
        const float dryR = r ? r[i] * in : dryL;
        float a = hpL.processSample(0, dryL);
        float b = r ? hpR.processSample(0, dryR) : a;
        a = std::tanh(a * (1.f + sat * 4.f));
        b = std::tanh(b * (1.f + sat * 4.f));
        // MIX: 0% = dry, 100% = processed.
        l[i] = dryL * (1.f - mix) + a * mix;
        if (r) r[i] = dryR * (1.f - mix) + b * mix;
    }
    juce::dsp::AudioBlock<float> block(buffer);
    juce::dsp::ProcessContextReplacing<float> ctx(block);
    comp.process(ctx);

    if (r != nullptr) {
        const float delayMs = 115.f + echo * 385.f;
        const float delaySamples = (float) (getSampleRate() * delayMs / 1000.0);
        delayL.setDelay(delaySamples);
        delayR.setDelay(delaySamples * 1.07f);
        for (int i=0;i<n;++i) {
            const float dl = l[i], dr = r[i];
            delayL.pushSample(0, dl);
            delayR.pushSample(0, dr);
            const float el = delayL.popSample(0);
            const float er = delayR.popSample(0);
            l[i] = dl + el * echo * 0.32f;
            r[i] = dr + er * echo * 0.32f;
        }
        juce::dsp::Reverb::Parameters rp;
        rp.roomSize = 0.25f + space * 0.68f;
        rp.damping = 0.48f;
        rp.wetLevel = space * 0.28f;
        rp.dryLevel = 1.0f;
        reverb.setParameters(rp);
        reverb.process(ctx);
    }
    buffer.applyGain(out);
}
void SpongeVoxAudioProcessor::applyPreset(int i)
{
    struct V { float tune, cut, comp, sat, space, delay, width; };
    static const V presets[] = {
        {62,95,58,14,30,22,125}, {42,110,72,28,12,8,105},
        {55,85,64,35,22,15,115}, {38,105,78,24,16,12,110},
        {28,90,82,32,20,10,100}
    };
    auto v = presets[juce::jlimit(0,4,i)];
    const char* ids[] = {"tune","lowcut","comp","sat","space","delay","width"};
    float vals[] = {v.tune,v.cut,v.comp,v.sat,v.space,v.delay,v.width};
    for (int k=0;k<7;++k) if (auto* p=parameters.getParameter(ids[k]))
        p->setValueNotifyingHost(p->convertTo0to1(vals[k]));
}
void SpongeVoxAudioProcessor::getStateInformation(juce::MemoryBlock& d)
{
    auto s=parameters.copyState(); std::unique_ptr<juce::XmlElement> x(s.createXml());
    copyXmlToBinary(*x,d);
}
void SpongeVoxAudioProcessor::setStateInformation(const void* d,int size)
{
    std::unique_ptr<juce::XmlElement> x(getXmlFromBinary(d,size));
    if(x && x->hasTagName(parameters.state.getType())) parameters.replaceState(juce::ValueTree::fromXml(*x));
}
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter(){ return new SpongeVoxAudioProcessor(); }
juce::AudioProcessorEditor*
SpongeVoxAudioProcessor::createEditor()
{
    return new SpongeVoxAudioProcessorEditor(*this);
}
