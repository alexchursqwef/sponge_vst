#include "PluginEditor.h"

SpongeVoxAudioProcessorEditor::SpongeVoxAudioProcessorEditor(SpongeVoxAudioProcessor& p)
: AudioProcessorEditor(&p), audio(p)
{
    setSize(900, 620);
    title.setText("SPONGE VOX", juce::dontSendNotification);
    title.setFont(juce::Font(juce::FontOptions(34.f, juce::Font::bold)));
    title.setColour(juce::Label::textColourId, juce::Colour(0xff16445b));
    addAndMakeVisible(title);
    subtitle.setText("UNDERWATER VOCAL LAB  •  CARTOON EDITION", juce::dontSendNotification);
    subtitle.setColour(juce::Label::textColourId, juce::Colour(0xff28647a));
    subtitle.setFont(juce::Font(juce::FontOptions(12.f, juce::Font::bold)));
    addAndMakeVisible(subtitle);
    mascot.setText("BOB THE SPONGE  •  VOCAL SIDEKICK", juce::dontSendNotification);
    mascot.setJustificationType(juce::Justification::centred);
    mascot.setColour(juce::Label::textColourId, juce::Colours::white);
    mascot.setColour(juce::Label::backgroundColourId, juce::Colour(0xfff39a28));
    mascot.setFont(juce::Font(juce::FontOptions(13.f, juce::Font::bold)));
    addAndMakeVisible(mascot);
    const char* ids[]={"tune","lowcut","comp","sat","space","delay","width","mix","input","output"};
    const char* names[]={"PITCH FEEL","LOW CUT","SQUASH","SPARKLE","BUBBLES","ECHO","WIDE","BLEND","INPUT","OUTPUT"};
    juce::Slider* sliders[]={&tune,&lowcut,&comp,&sat,&space,&delay,&width,&mix,&input,&output};
    for(int i=0;i<10;++i) {
        styleSlider(*sliders[i],i);
        addAndMakeVisible(*sliders[i]);
        labels[i].setText(names[i],juce::dontSendNotification);
        labels[i].setJustificationType(juce::Justification::centred);
        labels[i].setFont(juce::Font(juce::FontOptions(12.f,juce::Font::bold)));
        labels[i].setColour(juce::Label::textColourId,juce::Colour(0xff17445b));
        addAndMakeVisible(labels[i]);
        attach[i]=std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(audio.parameters,ids[i],*sliders[i]);
    }
    const char* pn[]={"ONDA","MELO","BENZ","WHITE","TRAPPA"};
    for(int i=0;i<5;++i){
        presets[i].setButtonText(pn[i]);
        presets[i].setColour(juce::TextButton::buttonColourId,juce::Colour(0xff00a9b8).withHue(.48f + i*.075f));
        presets[i].setColour(juce::TextButton::textColourOffId,juce::Colours::white);
        presets[i].setLookAndFeel(nullptr);
        presets[i].onClick=[this,i]{audio.applyPreset(i);};
        addAndMakeVisible(presets[i]);
    }
    status.setText("READY TO MAKE YOUR VOX POP!",juce::dontSendNotification);
    status.setColour(juce::Label::textColourId,juce::Colour(0xff176075));
    status.setFont(juce::Font(juce::FontOptions(13.f,juce::Font::bold)));
    addAndMakeVisible(status);
}
void SpongeVoxAudioProcessorEditor::styleSlider(juce::Slider& s,int i)
{
    s.setSliderStyle(i==7?juce::Slider::RotaryHorizontalVerticalDrag:juce::Slider::RotaryHorizontalVerticalDrag);
    s.setTextBoxStyle(juce::Slider::TextBoxBelow,false,70,20);
    s.setColour(juce::Slider::rotarySliderFillColourId,juce::Colour(0xff00aebe));
    s.setColour(juce::Slider::rotarySliderOutlineColourId,juce::Colour(0xffb5e9e9));
    s.setColour(juce::Slider::thumbColourId,juce::Colour(0xffffd447));
    s.setColour(juce::Slider::textBoxTextColourId,juce::Colour(0xff16445b));
    s.setColour(juce::Slider::textBoxBackgroundColourId,juce::Colour(0xffe6fbf7));
}
void SpongeVoxAudioProcessorEditor::paint(juce::Graphics& g)
{
    auto b=getLocalBounds().toFloat();
    g.fillAll(juce::Colour(0xff78e5e2));
    g.setColour(juce::Colour(0xffb8f5e8)); g.fillRoundedRectangle(b.reduced(12),26);
    g.setColour(juce::Colour(0xff20bdc5)); g.fillRoundedRectangle(juce::Rectangle<float>(18,105,864,82),22);
    // playful bubbles and coral silhouettes
    juce::Random r(19);
    for(int i=0;i<34;++i){float x=r.nextFloat()*880+10,y=r.nextFloat()*590+10,rad=3+r.nextFloat()*10;
        g.setColour(juce::Colours::white.withAlpha(.42f));g.fillEllipse(x,y,rad,rad);}
    g.setColour(juce::Colour(0xfff58eaa));
    for(int i=0;i<7;++i){float x=24.f+i*24.f;g.fillRoundedRectangle(x,548.f-(i%3)*8.f,10,58,5);}
    g.setColour(juce::Colour(0xff16445b));
    g.setFont(juce::Font(juce::FontOptions(12.f,juce::Font::bold)));
    g.drawText("PICK YOUR VOCAL VIBE",30,112,220,25,juce::Justification::centredLeft);
    g.setColour(juce::Colour(0xffffd447)); g.fillRoundedRectangle(24,198,852,385,24);
    g.setColour(juce::Colour(0xfffff2b0)); g.fillRoundedRectangle(31,205,838,371,20);
    g.setColour(juce::Colour(0xffef8b38)); g.fillRoundedRectangle(680,28,190,62,18);
    g.setColour(juce::Colours::white); g.setFont(juce::Font(juce::FontOptions(12.f,juce::Font::bold)));
    g.drawText("SPONGE LAB  /  V1",690,44,170,24,juce::Justification::centred);
}
void SpongeVoxAudioProcessorEditor::resized()
{
    title.setBounds(30,18,420,48); subtitle.setBounds(34,66,420,24);
    mascot.setBounds(480,34,185,44);
    const int px[]={25,197,369,541,713};
    for(int i=0;i<5;++i)presets[i].setBounds(px[i],139,155,36);
    juce::Slider* s[]={&tune,&lowcut,&comp,&sat,&space,&delay,&width,&mix,&input,&output};
    for(int i=0;i<10;++i){
        int col=i%5,row=i/5,x=34+col*170,y=230+row*166;
        labels[i].setBounds(x,y,150,22); s[i]->setBounds(x+12,y+22,126,126);
    }
    status.setBounds(30,584,600,24);
}
