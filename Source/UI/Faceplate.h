#pragma once
#include <JuceHeader.h>
#include "../Transport/Reels.h"
#include "../Rack/VisualProfile.h"
namespace magneto::ui {
inline void screw(juce::Graphics&g,juce::Point<float> c,float d,juce::Colour metal){
 auto q=juce::Rectangle<float>(d,d).withCentre(c);
 g.setColour(juce::Colour(0xff080c10));g.fillEllipse(q.expanded(.7f));
 g.setGradientFill(juce::ColourGradient(metal.brighter(.65f),q.getX(),q.getY(),metal.darker(.8f),q.getRight(),q.getBottom(),false));g.fillEllipse(q);
 g.setColour(juce::Colour(0xff27221e));g.drawLine(c.x-d*.27f,c.y+d*.16f,c.x+d*.27f,c.y-d*.16f,1.f);
}
inline void metallic(juce::Graphics& g,juce::Rectangle<float> r,juce::Colour c) {
 g.setGradientFill(juce::ColourGradient(c.brighter(.7f),r.getX(),r.getY(),c.darker(.6f),r.getX(),r.getBottom(),false));g.fillRoundedRectangle(r,4);
 g.setColour(c.brighter(.8f));g.drawRoundedRectangle(r.reduced(.7f),4,1);g.setColour(c.darker(.8f));g.drawRoundedRectangle(r.reduced(2),3,1);
 {juce::Graphics::ScopedSaveState save(g);g.reduceClipRegion(r.toNearestInt().reduced(3));g.setColour(juce::Colours::white.withAlpha(.08f));for(int y=int(r.getY())+3;y<r.getBottom();y+=3)g.drawHorizontalLine(y,r.getX(),r.getRight());}
}
inline juce::Point<float> polar(juce::Point<float> p,float r,float a){return p+juce::Point<float>(std::cos(a)*r,std::sin(a)*r);}
inline void wheel(juce::Graphics&g,juce::Point<float> c,float radius,float tapeRadius,float angle,juce::Colour metal,int spokes){
 auto circle=[&](float rr){return juce::Rectangle<float>(rr*2,rr*2).withCentre(c);};
 g.setColour(juce::Colour(0xff0a1015));g.fillEllipse(circle(radius));
 g.setGradientFill(juce::ColourGradient(juce::Colour(0xff79604b),c.x,c.y-tapeRadius,juce::Colour(0xff30251e),c.x,c.y+tapeRadius,false));g.fillEllipse(circle(tapeRadius));
 g.setColour(juce::Colour(0xff9a8265).withAlpha(.45f));for(float rr=tapeRadius*.55f;rr<tapeRadius;rr+=2.2f)g.drawEllipse(circle(rr),.4f);
 g.setColour(metal.brighter(.35f));g.drawEllipse(circle(radius*.98f),1.2f);g.setColour(metal.brighter(.15f));g.drawEllipse(circle(radius*.95f),1.f);g.setColour(metal.darker(.3f));g.drawEllipse(circle(radius*.91f),1.f);
 for(int i=0;i<spokes;i++){float a=angle+float(i)*juce::MathConstants<float>::twoPi/float(spokes);juce::Path p;p.startNewSubPath(polar(c,radius*.14f,a-.3f));p.quadraticTo(polar(c,radius*.52f,a-.45f),polar(c,radius*.88f,a-.22f));p.lineTo(polar(c,radius*.92f,a+.26f));p.quadraticTo(polar(c,radius*.48f,a+.05f),polar(c,radius*.14f,a+.3f));p.closeSubPath();g.setGradientFill(juce::ColourGradient(metal.brighter(.9f),polar(c,radius*.8f,a-.25f),metal.darker(.55f),polar(c,radius*.8f,a+.3f),false));g.fillPath(p);}
 g.setGradientFill(juce::ColourGradient(metal.brighter(.6f),c.x,c.y-radius*.17f,metal.darker(.8f),c.x,c.y+radius*.17f,false));g.fillEllipse(circle(radius*.22f));g.setColour(juce::Colour(0xff151b20));g.fillEllipse(circle(radius*.10f));g.setColour(metal.brighter(.8f));g.drawLine(juce::Line<float>(polar(c,radius*.09f,angle),polar(c,radius*.09f,angle+juce::MathConstants<float>::pi)),1.5f);
}
inline juce::Point<float> tangentDown(juce::Point<float> c,float r,juce::Point<float> guide,bool left){
 auto v=guide-c;float d=std::sqrt(v.x*v.x+v.y*v.y);if(d<=r)return {c.x,c.y+r};float a=std::atan2(v.y,v.x)+(left?1.f:-1.f)*std::acos(r/d);return polar(c,r,a);
}
inline void reelPlate(juce::Graphics&g,juce::Rectangle<float> r,transport::Frame f,int variant){
 if(r.getWidth()<20||r.getHeight()<20)return;auto style=rack::profile(variant);auto metal=juce::Colour(style.metal);metallic(g,r,metal.darker(.3f));
 float sd=juce::jlimit(3.f,7.f,r.getHeight()*.04f);for(float x:{r.getX()+sd,r.getRight()-sd})for(float y:{r.getY()+sd,r.getBottom()-sd})screw(g,{x,y},sd,metal);
 auto inner=r.reduced(r.getWidth()*.045f,r.getHeight()*.13f);g.setColour(juce::Colour(0xff10191f));g.fillRoundedRectangle(inner,5);g.setColour(metal);g.drawRoundedRectangle(inner,5,1.3f);{juce::Graphics::ScopedSaveState clip(g);g.reduceClipRegion(inner.toNearestInt().reduced(4));g.setColour(juce::Colours::white.withAlpha(.045f));for(int y=int(inner.getY())+4;y<int(inner.getBottom());y+=3)g.drawHorizontalLine(y,inner.getX(),inner.getRight());}
 float radius=juce::jmin(inner.getHeight()*.43f,inner.getWidth()*.19f);auto c1=juce::Point<float>(inner.getX()+inner.getWidth()*.26f,inner.getY()+inner.getHeight()*.44f),c2=juce::Point<float>(inner.getX()+inner.getWidth()*.74f,c1.y);
 float r1=radius*.87f*float(f.supply/.133),r2=radius*.87f*float(f.takeup/.133);
 auto guide1=juce::Point<float>(inner.getX()+inner.getWidth()*.34f,inner.getBottom()-5),guide2=juce::Point<float>(inner.getX()+inner.getWidth()*.66f,guide1.y);
 auto left=tangentDown(c1,r1,guide1,true),right=tangentDown(c2,r2,guide2,false);
 juce::Path tape;tape.startNewSubPath(left);tape.lineTo(guide1);tape.lineTo(guide2);tape.lineTo(right);g.setColour(juce::Colour(0xff9e7450));g.strokePath(tape,juce::PathStrokeType(2.f));
 wheel(g,c1,radius,r1,float(f.a),metal,style.spokes);wheel(g,c2,radius,r2,float(f.b),metal,style.spokes);
 if(style.perforated){for(auto entry:{std::pair<juce::Point<float>,float>{c1,float(f.a)},{c2,float(f.b)}}){for(int i=0;i<12;i++){auto pt=polar(entry.first,radius*.81f,entry.second+float(i)*juce::MathConstants<float>::twoPi/12.f);g.setColour(juce::Colour(0xff15191b));g.fillEllipse(juce::Rectangle<float>(radius*.11f,radius*.11f).withCentre(pt));}}}
 for(auto c:{guide1,guide2}){g.setColour(metal.brighter(.6f));g.fillEllipse(juce::Rectangle<float>(6,6).withCentre(c));}
 auto head=juce::Rectangle<float>(inner.getWidth()*.25f,inner.getHeight()*.13f).withCentre({inner.getCentreX(),guide1.y-2});metallic(g,head,metal.darker(.6f));
 auto counter=juce::Rectangle<float>(inner.getWidth()*.15f,inner.getHeight()*.17f).withCentre({inner.getCentreX(),inner.getY()+inner.getHeight()*.26f});g.setColour(juce::Colour(0xff0b1115));g.fillRoundedRectangle(counter,2);g.setColour(juce::Colour(0xffe6ce9e));g.setFont(juce::jlimit(7.f,13.f,counter.getHeight()*.65f));g.drawText(juce::String::formatted("%03d",int(f.position*999)),counter.toNearestInt(),juce::Justification::centred);
 g.setFont(juce::jlimit(7.f,12.f,r.getHeight()*.07f));g.drawText("L I B E R T Y",r.withHeight(r.getHeight()*.12f).reduced(8,0).toNearestInt(),juce::Justification::centredLeft);
}
inline void faceplate(juce::Graphics&g,juce::Rectangle<float>r,transport::Frame f,int id){
 using rack::Kind;auto p=rack::profile(id);
 if(p.kind==Kind::reel||p.kind==Kind::wire||p.kind==Kind::film){reelPlate(g,r,f,id);return;}
 auto metal=juce::Colour(p.metal);metallic(g,r,metal.darker(.3f));
 auto q=r.reduced(r.getWidth()*.045f,r.getHeight()*.13f);
 g.setColour(juce::Colour(0xff11191e));g.fillRoundedRectangle(q,5);g.setColour(metal);g.drawRoundedRectangle(q,5,1.3f);
 float rad=juce::jmin(q.getHeight()*.33f,q.getWidth()*.12f);
 auto c1=juce::Point<float>(q.getX()+q.getWidth()*.28f,q.getCentreY()),c2=juce::Point<float>(q.getX()+q.getWidth()*.72f,q.getCentreY());
 if(p.kind==Kind::cassette){
   auto shell=q.reduced(q.getWidth()*.15f,q.getHeight()*.1f);g.setColour(juce::Colour(0xff333d40));g.fillRoundedRectangle(shell,7);g.setColour(metal.brighter(.7f));g.drawRoundedRectangle(shell,7,1);
   wheel(g,c1,rad,rad*.75f,float(f.a),metal,6);wheel(g,c2,rad,rad*.55f,float(f.b),metal,6);
   juce::Path tape;tape.startNewSubPath(c1.x,c1.y+rad*.7f);tape.lineTo(c1.x,q.getBottom()-5);tape.lineTo(c2.x,q.getBottom()-5);tape.lineTo(c2.x,c2.y+rad*.5f);g.setColour(juce::Colour(0xffa77e55));g.strokePath(tape,juce::PathStrokeType(1.7f));
 }else if(p.kind==Kind::loop){
   auto path=q.reduced(rad*.7f);g.setColour(juce::Colour(0xff916d4e));g.drawRoundedRectangle(path,rad,2);wheel(g,c1,rad,rad*.85f,float(f.a),metal,3);wheel(g,c2,rad*.45f,rad*.35f,float(f.b),metal,3);
   for(int i=0;i<3;i++){auto h=juce::Rectangle<float>(rad*.22f,rad*.38f).withCentre({q.getCentreX()+float(i-1)*rad*.52f,q.getBottom()-rad*.45f});metallic(g,h,metal);}
 }else{
   float rr=rad*1.25f;auto c=juce::Point<float>(q.getX()+q.getWidth()*.38f,q.getCentreY());
   if(p.kind==Kind::drum){for(int i=3;i>0;i--){auto v=c+juce::Point<float>(0,float(i)*rr*.15f);g.setColour(metal.darker(.15f*float(i)));g.fillEllipse(juce::Rectangle<float>(rr*2,rr*2).withCentre(v));}}
   wheel(g,c,rr,rr*.84f,float(f.a),metal,5);
   g.setColour(metal.brighter(.5f));g.fillEllipse(juce::Rectangle<float>(rad*.7f,rad*.7f).withCentre(c2));
 }
 g.setColour(juce::Colour(0xffe6ce9e));g.setFont(juce::jlimit(7.f,12.f,r.getHeight()*.08f));g.drawText(p.kind==Kind::cassette?"CASSETTE":p.kind==Kind::loop?"TAPE LOOP":p.kind==Kind::drum?"MAGNETIC DRUM":"MAGNETIC DISC",r.withHeight(r.getHeight()*.13f).reduced(8,0).toNearestInt(),juce::Justification::centredLeft);
}
class AnalogLook final:public juce::LookAndFeel_V4{
public:
 AnalogLook(){setColour(juce::ComboBox::backgroundColourId,juce::Colour(0xff152131));setColour(juce::ComboBox::outlineColourId,juce::Colour(0xff8e744b));setColour(juce::ComboBox::textColourId,juce::Colour(0xfff4ead6));setColour(juce::TextButton::buttonColourId,juce::Colour(0xff192434));setColour(juce::TextButton::buttonOnColourId,juce::Colour(0xff685134));setColour(juce::TextButton::textColourOffId,juce::Colour(0xfff4ead6));setColour(juce::TextButton::textColourOnId,juce::Colour(0xfff4ead6));}
 juce::Font getComboBoxFont(juce::ComboBox& b) override {if(bool(b.getProperties()["rackTitle"]))return juce::Font(juce::FontOptions("Georgia",juce::jlimit(9.f,23.f,float(b.getHeight())*.76f),juce::Font::bold));return juce::LookAndFeel_V4::getComboBoxFont(b);}
 void drawComboBox(juce::Graphics&g,int width,int height,bool down,int x,int y,int w,int h,juce::ComboBox& b) override {
 if(bool(b.getProperties()["rackTitle"])){g.setColour(juce::Colour(0xffb6975c));if(down)g.fillRoundedRectangle(0.f,0.f,float(width),float(height),3.f);return;}
 juce::LookAndFeel_V4::drawComboBox(g,width,height,down,x,y,w,h,b);
 }
 void drawRotarySlider(juce::Graphics&g,int x,int y,int w,int h,float p,float start,float end,juce::Slider&) override{
 float d=float(juce::jmin(w,h))*.78f-3;if(d<=0)return;auto r=juce::Rectangle<float>(d,d).withCentre({float(x)+float(w)*.5f,float(y)+float(h)*.5f});g.setColour(juce::Colour(0xff0b111a));g.fillEllipse(r);g.setColour(juce::Colour(0xffc9a45c));g.drawEllipse(r.reduced(1),1.2f);for(int i=0;i<=10;i++){float angle=start+(end-start)*float(i)/10.f-juce::MathConstants<float>::halfPi;g.setColour(juce::Colour(0xffc9a45c).withAlpha(i%5==0?.9f:.45f));g.drawLine(juce::Line<float>(polar(r.getCentre(),d*.43f,angle),polar(r.getCentre(),d*.49f,angle)),i%5==0?1.2f:.7f);}
 auto q=r.reduced(d*.15f);g.setGradientFill(juce::ColourGradient(juce::Colour(0xff66717d),q.getX(),q.getY(),juce::Colour(0xff111a28),q.getRight(),q.getBottom(),false));g.fillEllipse(q);for(int i=0;i<32;i++){float a=float(i)*juce::MathConstants<float>::twoPi/32.f;g.setColour(juce::Colour(0xffc3c4c0).withAlpha(.16f));g.drawLine(juce::Line<float>(polar(r.getCentre(),d*.27f,a),polar(r.getCentre(),d*.34f,a)),.6f);}g.setColour(juce::Colour(0xff9c9587));g.drawEllipse(q.reduced(1),.7f);g.setColour(juce::Colour(0xffead5a9));float a=start+p*(end-start)-juce::MathConstants<float>::halfPi;g.drawLine(juce::Line<float>(polar(r.getCentre(),d*.20f,a),polar(r.getCentre(),d*.37f,a)),1.8f);
}};
}
