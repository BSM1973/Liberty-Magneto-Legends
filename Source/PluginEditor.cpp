#include "PluginEditor.h"
#include "UI/Geometry.h"
namespace {
const auto gold=juce::Colour(0xffc9a45c);
const auto ivory=juce::Colour(0xfff4ead6);
const auto navy=juce::Colour(0xff101b2d);
}
MagnetoEditor::MagnetoEditor(MagnetoProcessor& p) : AudioProcessorEditor(p) {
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
    setSize(1280,800);
}
void MagnetoEditor::paint(juce::Graphics& g) {
    g.fillAll(juce::Colour(0xff080f1d));
    auto ref=magneto::ui::layout(getWidth(),getHeight());
    auto rect=[](magneto::ui::Rect q){return juce::Rectangle<int>(q.x,q.y,q.w,q.h);};
    auto header=rect(ref[0]);
    auto footer=rect(ref[4]);
    auto bounds=rect(ref[3]);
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
    auto panel=bounds.reduced(0,8);
    g.setColour(navy); g.fillRoundedRectangle(panel.toFloat(),4.f);
    g.setColour(gold); g.drawRoundedRectangle(panel.toFloat(),4.f,1.f);
    g.setFont(24.f); g.drawText("v0.1.1 / FOUNDATION",panel.reduced(20).removeFromTop(40),juce::Justification::centredLeft);
    g.setColour(ivory); g.setFont(16.f);
    g.drawFittedText(juce::String::fromUTF8("Moteur de gain initial — les machines et les dix pages seront intégrées après validation."),panel.reduced(20).withTrimmedTop(50),juce::Justification::centredTop,3);
    g.setColour(gold); g.setFont(24.f);
    g.drawText("MASTER",footer.reduced(18).removeFromLeft(160),juce::Justification::centredLeft);
}
void MagnetoEditor::resized() {
    auto q=magneto::ui::layout(getWidth(),getHeight())[4];
    auto footer=juce::Rectangle<int>(q.x,q.y,q.w,q.h).reduced(8);
    footer.removeFromLeft(180);
    const int w=footer.getWidth()/3;
    auto layoutControl=[&](juce::Slider& s,juce::Label& l) {
        auto area=footer.removeFromLeft(w);
        l.setBounds(area.removeFromBottom(18));
        s.setBounds(area.withSizeKeepingCentre(100,area.getHeight()));
    };
    layoutControl(input,inputLabel); layoutControl(mix,mixLabel); layoutControl(output,outputLabel);
}
