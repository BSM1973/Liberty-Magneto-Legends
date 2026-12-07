#pragma once
#include <JuceHeader.h>
#include "../Transport/Reels.h"
namespace magneto::ui {
inline void metallic(juce::Graphics& g,juce::Rectangle<float> r,juce::Colour c) {
 g.setGradientFill(juce::ColourGradient(c.brighter(.7f),r.getX(),r.getY(),c.darker(.6f),r.getX(),r.getBottom(),false));g.fillRoundedRectangle(r,4);
 g.setColour(c.brighter(.8f));g.drawRoundedRectangle(r.reduced(.7f),4,1);
 {juce::Graphics::ScopedSaveState save(g);g.reduceClipRegion(r.toNearestInt().reduced(3));g.setColour(juce::Colours::white.withAlpha(.08f));for(int y=int(r.getY())+3;y<r.getBottom();y+=3)g.drawHorizontalLine(y,r.getX(),r.getRight());}
}
inline juce::Point<float> polar(juce::Point<float> p,float r,float a){return p+juce::Point<float>(std::cos(a)*r,std::sin(a)*r);}
inline void wheel(juce::Graphics&g,juce::Point<float> c,float radius,float tapeRadius,float angle,juce::Colour metal,int spokes){
 auto circle=[&](float rr){return juce::Rectangle<float>(rr*2,rr*2).withCentre(c);};
 g.setColour(juce::Colour(0xff0a1015));g.fillEllipse(circle(radius));
 g.setGradientFill(juce::ColourGradient(juce::Colour(0xff79604b),c.x,c.y-tapeRadius,juce::Colour(0xff30251e),c.x,c.y+tapeRadius,false));g.fillEllipse(circle(tapeRadius));
 g.setColour(juce::Colour(0xff9a8265).withAlpha(.45f));for(float rr=tapeRadius*.55f;rr<tapeRadius;rr+=2.2f)g.drawEllipse(circle(rr),.4f);
 g.setColour(metal.brighter(.35f));g.drawEllipse(circle(radius*.98f),1.2f);g.setColour(metal.darker(.3f));g.drawEllipse(circle(radius*.91f),1.f);
 for(int i=0;i<spokes;i++){float a=angle+float(i)*juce::MathConstants<float>::twoPi/float(spokes);juce::Path p;p.startNewSubPath(polar(c,radius*.14f,a-.3f));p.quadraticTo(polar(c,radius*.52f,a-.45f),polar(c,radius*.88f,a-.22f));p.lineTo(polar(c,radius*.92f,a+.26f));p.quadraticTo(polar(c,radius*.48f,a+.05f),polar(c,radius*.14f,a+.3f));p.closeSubPath();g.setGradientFill(juce::ColourGradient(metal.brighter(.9f),polar(c,radius*.8f,a-.25f),metal.darker(.55f),polar(c,radius*.8f,a+.3f),false));g.fillPath(p);}
 g.setGradientFill(juce::ColourGradient(metal.brighter(.6f),c.x,c.y-radius*.17f,metal.darker(.8f),c.x,c.y+radius*.17f,false));g.fillEllipse(circle(radius*.22f));g.setColour(juce::Colour(0xff151b20));g.fillEllipse(circle(radius*.10f));g.setColour(metal.brighter(.8f));g.drawLine(juce::Line<float>(polar(c,radius*.09f,angle),polar(c,radius*.09f,angle+juce::MathConstants<float>::pi)),1.5f);
}
inline juce::Point<float> tangentDown(juce::Point<float> c,float r,juce::Point<float> guide,bool left){
 auto v=guide-c;float d=std::sqrt(v.x*v.x+v.y*v.y);if(d<=r)return {c.x,c.y+r};float a=std::atan2(v.y,v.x)+(left?1.f:-1.f)*std::acos(r/d);return polar(c,r,a);
}
inline void faceplate(juce::Graphics&g,juce::Rectangle<float> r,transport::Frame f,int variant){
 if(r.getWidth()<20||r.getHeight()<20)return;auto metal=variant%3==1?juce::Colour(0xff97815e):variant%3==2?juce::Colour(0xff62727d):juce::Colour(0xff888e90);metallic(g,r,metal.darker(.3f));
 auto inner=r.reduced(r.getWidth()*.045f,r.getHeight()*.13f);g.setColour(juce::Colour(0xff10191f));g.fillRoundedRectangle(inner,5);g.setColour(metal);g.drawRoundedRectangle(inner,5,1.3f);
 float radius=juce::jmin(inner.getHeight()*.43f,inner.getWidth()*.19f);auto c1=juce::Point<float>(inner.getX()+inner.getWidth()*.26f,inner.getY()+inner.getHeight()*.44f),c2=juce::Point<float>(inner.getX()+inner.getWidth()*.74f,c1.y);
 float r1=radius*.87f*float(f.supply/.133),r2=radius*.87f*float(f.takeup/.133);
 auto guide1=juce::Point<float>(inner.getX()+inner.getWidth()*.34f,inner.getBottom()-5),guide2=juce::Point<float>(inner.getX()+inner.getWidth()*.66f,guide1.y);
 auto left=tangentDown(c1,r1,guide1,true),right=tangentDown(c2,r2,guide2,false);
 juce::Path tape;tape.startNewSubPath(left);tape.lineTo(guide1);tape.lineTo(guide2);tape.lineTo(right);g.setColour(juce::Colour(0xff9e7450));g.strokePath(tape,juce::PathStrokeType(2.f));
 wheel(g,c1,radius,r1,float(f.a),metal,variant%4==0?5:3);wheel(g,c2,radius,r2,float(f.b),metal,variant%4==0?5:3);
 for(auto c:{guide1,guide2}){g.setColour(metal.brighter(.6f));g.fillEllipse(juce::Rectangle<float>(6,6).withCentre(c));}
 auto head=juce::Rectangle<float>(inner.getWidth()*.25f,inner.getHeight()*.13f).withCentre({inner.getCentreX(),guide1.y-2});metallic(g,head,metal.darker(.6f));
 auto counter=juce::Rectangle<float>(inner.getWidth()*.15f,inner.getHeight()*.17f).withCentre({inner.getCentreX(),inner.getY()+inner.getHeight()*.26f});g.setColour(juce::Colour(0xff0b1115));g.fillRoundedRectangle(counter,2);g.setColour(juce::Colour(0xffe6ce9e));g.setFont(juce::jlimit(7.f,13.f,counter.getHeight()*.65f));g.drawText(juce::String::formatted("%03d",int(f.position*999)),counter.toNearestInt(),juce::Justification::centred);
 g.setFont(juce::jlimit(7.f,12.f,r.getHeight()*.07f));g.drawText("L I B E R T Y",r.withHeight(r.getHeight()*.12f).reduced(8,0).toNearestInt(),juce::Justification::centredLeft);
}
class AnalogLook final:public juce::LookAndFeel_V4{
public:void drawRotarySlider(juce::Graphics&g,int x,int y,int w,int h,float p,float start,float end,juce::Slider&) override{
 float d=float(juce::jmin(w,h))-5;if(d<=0)return;auto r=juce::Rectangle<float>(d,d).withCentre({float(x)+float(w)*.5f,float(y)+float(h)*.5f});g.setColour(juce::Colour(0xff0b111a));g.fillEllipse(r);g.setColour(juce::Colour(0xffc9a45c));g.drawEllipse(r.reduced(1),1.2f);auto q=r.reduced(d*.15f);g.setGradientFill(juce::ColourGradient(juce::Colour(0xff66717d),q.getX(),q.getY(),juce::Colour(0xff111a28),q.getRight(),q.getBottom(),false));g.fillEllipse(q);g.setColour(juce::Colour(0xffead5a9));float a=start+p*(end-start)-juce::MathConstants<float>::halfPi;g.drawLine(juce::Line<float>(polar(r.getCentre(),d*.20f,a),polar(r.getCentre(),d*.37f,a)),1.8f);
}};
}
