#include "PluginEditor.h"
#include "UI/Geometry.h"
#include "Rack/Rack.h"
namespace {
const auto gold=juce::Colour(0xffc9a45c);
const auto ivory=juce::Colour(0xfff4ead6);
const auto navy=juce::Colour(0xff101b2d);
}
MagnetoEditor::MagnetoEditor(MagnetoProcessor& p) : AudioProcessorEditor(p) {
    setLookAndFeel(&analogLook);
    setResizable(true,true);
    setResizeLimits(960,600,1920,1200);
    for (auto* s : {&input,&mix,&output}) {
        s->setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
        s->setTextBoxStyle(juce::Slider::TextBoxBelow,false,78,20);
        s->setColour(juce::Slider::rotarySliderFillColourId,gold);
        s->setColour(juce::Slider::textBoxTextColourId,ivory);
        s->setColour(juce::Slider::textBoxOutlineColourId,gold);
        addAndMakeVisible(*s);
    }
    input.setTextValueSuffix(" dB"); output.setTextValueSuffix(" dB"); mix.setTextValueSuffix(" %");
    inputLabel.setText(juce::String::fromUTF8("Entrée"),juce::dontSendNotification);
    mixLabel.setText("Mixage",juce::dontSendNotification);
    outputLabel.setText("Sortie",juce::dontSendNotification);
    for(auto* l : {&inputLabel,&mixLabel,&outputLabel}) {
        l->setJustificationType(juce::Justification::centred);
        l->setColour(juce::Label::textColourId,ivory);
        addAndMakeVisible(*l);
    }
    inputAttachment=std::make_unique<Attachment>(p.parameters,"input",input);
    mixAttachment=std::make_unique<Attachment>(p.parameters,"mix",mix);
    outputAttachment=std::make_unique<Attachment>(p.parameters,"output",output);
    for(auto* b:{&play,&stop,&rewind,&fast})addAndMakeVisible(*b);
    auto mode=[this](magneto::transport::Mode m){for(auto& r:reels)r.mode(m);};
    play.onClick=[mode]{mode(magneto::transport::Mode::play);};stop.onClick=[mode]{mode(magneto::transport::Mode::stop);};rewind.onClick=[mode]{mode(magneto::transport::Mode::rewind);};fast.onClick=[mode]{mode(magneto::transport::Mode::fastForward);};
    speed.addItem("7.5 IPS",1);speed.addItem("15 IPS",2);speed.addItem("30 IPS",3);speed.setSelectedId(2,juce::dontSendNotification);speed.onChange=[this]{for(auto&r:reels)r.speed(speed.getSelectedId()==1?7.5:speed.getSelectedId()==3?30.:15.);};addAndMakeVisible(speed);
    for(size_t i=0;i<reels.size();++i)reels[i].seek(.12+.09*double(i));
    setSize(1568,986);lastTick=juce::Time::getMillisecondCounterHiRes();startTimerHz(30);
}
void MagnetoEditor::paint(juce::Graphics& g) {
    g.fillAll(juce::Colour(0xff080f1d));
    auto a=magneto::ui::layout(getWidth(),getHeight());
    auto cv=[](magneto::ui::Rect q){return juce::Rectangle<int>(q.x,q.y,q.w,q.h);};
    auto header=cv(a[0]);auto footer=cv(a[4]);auto bounds=cv(a[3]);
    g.setGradientFill(juce::ColourGradient(navy,0.f,0.f,juce::Colour(0xff080f1d),float(getWidth()),float(getHeight()),false));
    g.fillRoundedRectangle(header.toFloat(),4.f);
    g.fillRoundedRectangle(footer.toFloat(),4.f);
    g.setColour(gold);
    g.drawRoundedRectangle(header.toFloat(),4.f,1.f);
    g.drawRoundedRectangle(footer.toFloat(),4.f,1.f);
    g.setFont(14.f);
    g.drawText("LIBERTY MUSIC SOFTWARE",header.reduced(16).removeFromTop(18),juce::Justification::centredLeft);
    g.setFont(32.f);
    g.drawText("MAGNETO LEGENDS",header.reduced(16).withTrimmedTop(18).withTrimmedBottom(12),juce::Justification::centredLeft);
    g.setFont(14.f);
    g.drawText("Vintage Soul. Modern Power.",header.reduced(16).removeFromBottom(16),juce::Justification::centredLeft);
    const int models[]={0,9,21,28,36,32,1,5};
    g.setColour(gold);g.setFont(13.f);g.drawText(juce::String::fromUTF8("RACK MAGNÉTIQUE — APERÇU MÉCANIQUE (DSP BANDE NON ACTIF)"),cv(a[1]),juce::Justification::centredLeft);
    for(int i=0;i<8;i++){auto card=cv(magneto::ui::slot(a[3],i));g.setColour(navy);g.fillRoundedRectangle(card.toFloat(),5);g.setColour(gold);g.drawRoundedRectangle(card.toFloat().reduced(.5f),5,1);auto q=card.reduced(8);auto title=q.removeFromTop(juce::jmax(22,q.getHeight()/9));g.setFont(juce::jlimit(12.f,20.f,float(title.getHeight())*.7f));g.drawFittedText(juce::String::formatted("%02d  ",i+1)+juce::String(magneto::rack::names[size_t(models[i])].data()),title,juce::Justification::centredLeft,1);auto status=q.removeFromBottom(20);g.setFont(11.f);g.setColour(ivory);g.drawText("TRANSPORT VISUEL",status,juce::Justification::centredLeft);magneto::ui::faceplate(g,q.toFloat().reduced(3),reels[size_t(i)].frame(),i);}
    g.setColour(gold); g.setFont(24.f);
    g.drawText("MASTER",footer.reduced(18).removeFromLeft(160),juce::Justification::centredLeft);
}
void MagnetoEditor::resized() {
    auto a=magneto::ui::layout(getWidth(),getHeight());auto m=a[4];auto footer=juce::Rectangle<int>(m.x,m.y,m.w,m.h).reduced(8);
    auto t=a[2];auto controls=juce::Rectangle<int>(t.x,t.y,t.w,t.h).removeFromRight(juce::jmin(490,t.w));int bw=controls.getWidth()/5;for(auto*b:{&play,&stop,&rewind,&fast})b->setBounds(controls.removeFromLeft(bw).reduced(2));speed.setBounds(controls.reduced(2));
    footer.removeFromLeft(180);
    const int w=footer.getWidth()/3;
    auto layoutControl=[&](juce::Slider& s,juce::Label& l) {
        auto area=footer.removeFromLeft(w);
        l.setBounds(area.removeFromBottom(18));
        s.setBounds(area.withSizeKeepingCentre(100,area.getHeight()));
    };
    layoutControl(input,inputLabel); layoutControl(mix,mixLabel); layoutControl(output,outputLabel);
}

void MagnetoEditor::timerCallback(){double now=juce::Time::getMillisecondCounterHiRes();double dt=(now-lastTick)*.001;lastTick=now;for(auto&r:reels)r.advance(dt);auto a=magneto::ui::layout(getWidth(),getHeight())[3];repaint(juce::Rectangle<int>(a.x,a.y,a.w,a.h));}
