#include "PluginEditor.h"
#include "UI/Geometry.h"
namespace {
const auto gold=juce::Colour(0xffc9a45c), ivory=juce::Colour(0xfff4ead6), navy=juce::Colour(0xff101b2d);
const char* names[]={"RACK","MACHINES","LABO BANDE","ROUTAGE","MODULATION","ANALYSEURS","LABO PRESETS","INTELLIGENCE","HISTOIRE & SON","RÉGLAGES"};
juce::Rectangle<int> rect(magneto::ui::Rect q){return {q.x,q.y,q.w,q.h};}
void panel(juce::Graphics& g,juce::Rectangle<int> r){
 auto f=r.toFloat();g.setGradientFill(juce::ColourGradient(juce::Colour(0xff26364a),f.getX(),f.getY(),navy,f.getX(),f.getBottom(),false));g.fillRoundedRectangle(f,4);
 {juce::Graphics::ScopedSaveState keep(g);g.reduceClipRegion(r.reduced(3));g.setColour(juce::Colours::white.withAlpha(.032f));for(int y=r.getY()+3;y<r.getBottom();y+=4)g.drawHorizontalLine(y,float(r.getX()),float(r.getRight()));}
 g.setColour(gold.withAlpha(.75f));g.drawRoundedRectangle(f.reduced(.5f),4,1);
}
void vuMeter(juce::Graphics&g,juce::Rectangle<float> r,float val){
 g.setColour(juce::Colour(0xff080c13));g.fillRoundedRectangle(r,4);
 auto f=r.reduced(3);g.setGradientFill(juce::ColourGradient(juce::Colour(0xffffe5ad),f.getX(),f.getY(),juce::Colour(0xffb98149),f.getX(),f.getBottom(),false));g.fillRoundedRectangle(f,2);
 auto c=juce::Point<float>(f.getCentreX(),f.getBottom()-2);float radius=juce::jmin(f.getWidth()*.48f,f.getHeight()*.92f);
 auto point=[&](float t,float k){float a=-1.05f+t*2.1f;return c+juce::Point<float>(std::sin(a)*radius*k,-std::cos(a)*radius*k);};
 for(int i=0;i<11;++i){g.setColour(i>8?juce::Colour(0xffa32922):juce::Colour(0xff594029));g.drawLine(juce::Line<float>(point(i*.1f,.76f),point(i*.1f,1.f)),.8f);}
 float db=juce::Decibels::gainToDecibels(val,-60.f)+18.f;float n=juce::jlimit(0.f,1.f,(db+20.f)/23.f);
 g.setColour(juce::Colour(0xff633328));g.drawLine(juce::Line<float>(c,point(n,.87f)),1.1f);
 g.setFont(9.f);g.drawText("VU",f.toNearestInt().withTrimmedTop(int(f.getHeight()*.45f)),juce::Justification::centred);
 g.setColour(gold);g.drawRoundedRectangle(r.reduced(.5f),4,1);
}
}
MagnetoEditor::MagnetoEditor(MagnetoProcessor&p):AudioProcessorEditor(p),processor(p){
 setResizable(true,true);setResizeLimits(960,600,1920,1200);
 const char* ids[]={"input","mix","width","output"};const char* captions[]={"Entrée","Mixage","Largeur","Sortie"};
 for(int i=0;i<10;i++){auto& b=tabs[size_t(i)];b.setButtonText(juce::String::formatted("%02d  ",i+1)+juce::String::fromUTF8(names[i]));b.setColour(juce::TextButton::buttonColourId,navy);b.setColour(juce::TextButton::buttonOnColourId,juce::Colour(0xff685134));b.setColour(juce::TextButton::textColourOffId,ivory);b.setColour(juce::TextButton::textColourOnId,ivory);b.setClickingTogglesState(false);b.onClick=[this,i]{page=i;for(int j=0;j<10;j++)tabs[size_t(j)].setToggleState(j==i,juce::dontSendNotification);repaint();};addAndMakeVisible(b);}
 tabs[0].setToggleState(true,juce::dontSendNotification);
 for(int i=0;i<4;i++){auto& k=knobs[size_t(i)];k.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);k.setTextBoxStyle(juce::Slider::TextBoxBelow,false,66,15);k.setColour(juce::Slider::rotarySliderFillColourId,gold);k.setColour(juce::Slider::textBoxTextColourId,ivory);k.setColour(juce::Slider::textBoxOutlineColourId,juce::Colours::transparentBlack);k.setTextValueSuffix(i==0||i==3?" dB":" %");addAndMakeVisible(k);auto& l=labels[size_t(i)];l.setText(juce::String::fromUTF8(captions[i]),juce::dontSendNotification);l.setJustificationType(juce::Justification::centred);l.setColour(juce::Label::textColourId,ivory);addAndMakeVisible(l);attachments[size_t(i)]=std::make_unique<Attachment>(p.parameters,ids[i],k);}
 setSize(1568,986);startTimerHz(30);
}
void MagnetoEditor::timerCallback(){for(int i=0;i<4;i++){float target=processor.meter(i%2,i>=2);vu[size_t(i)]+=(target-vu[size_t(i)])*(target>vu[size_t(i)]?.22f:.10f);}repaint(rect(magneto::ui::layout(getWidth(),getHeight())[4]));}
void MagnetoEditor::paint(juce::Graphics&g){
 g.fillAll(juce::Colour(0xff080f1d));auto a=magneto::ui::layout(getWidth(),getHeight());auto header=rect(a[0]),content=rect(a[3]),master=rect(a[4]);
 panel(g,header);panel(g,content);panel(g,master);
 g.setColour(gold);auto text=header.reduced(18,6);g.setFont(12.f);g.drawText("LIBERTY MUSIC SOFTWARE",text.removeFromTop(17),juce::Justification::centredLeft);
 g.setFont(juce::Font(juce::FontOptions("Georgia",juce::jlimit(20.f,35.f,float(header.getHeight())*.4f),juce::Font::bold)));g.drawText("MAGNETO LEGENDS",text.removeFromTop(juce::jmax(20,text.getHeight()-17)),juce::Justification::centredLeft);
 g.setFont(12.f);g.drawText("Vintage Soul. Modern Power.",text,juce::Justification::centredLeft);
 g.setFont(14.f);g.drawText(juce::String::fromUTF8(names[page])+"   |   v0.1.3 QA",rect(a[2]),juce::Justification::centredLeft);
 g.setFont(24.f);g.drawText(juce::String::fromUTF8(names[page]),content.reduced(20).removeFromTop(40),juce::Justification::centredLeft);
 g.setColour(ivory);g.setFont(15.f);g.drawFittedText(juce::String::fromUTF8("Navigation native — contenu de cette page en développement. Aucun moteur magnétique actif."),content.reduced(20).withTrimmedTop(50),juce::Justification::centredTop,3);
 auto m=master.toFloat();g.setColour(gold);g.setFont(juce::Font(juce::FontOptions("Georgia",juce::jmin(24.f,m.getHeight()*.32f),juce::Font::bold)));g.drawText("MASTER",m.withWidth(m.getWidth()*.12f).reduced(8).toNearestInt(),juce::Justification::centredLeft);
 for(int i=0;i<4;i++){float x=(i<2?.12f+i*.073f:.67f+(i-2)*.073f);auto f=juce::Rectangle<float>(m.getX()+m.getWidth()*x,m.getY()+m.getHeight()*.25f,m.getWidth()*.067f,m.getHeight()*.55f);vuMeter(g,f,vu[size_t(i)]);}
}
void MagnetoEditor::resized(){auto a=magneto::ui::layout(getWidth(),getHeight());auto t=rect(a[1]);for(int i=0;i<10;i++){int x=t.getX()+t.getWidth()*i/10;int right=t.getX()+t.getWidth()*(i+1)/10;tabs[size_t(i)].setBounds(x,t.getY(),right-x-4,t.getHeight());}auto m=rect(a[4]);for(int i=0;i<4;i++){auto x=m.getX()+int(m.getWidth()*(.285+.093*i));auto w=int(m.getWidth()*.083);auto r=juce::Rectangle<int>(x,m.getY()+2,w,m.getHeight()-4);labels[size_t(i)].setBounds(r.removeFromBottom(15));knobs[size_t(i)].setBounds(r);}}
