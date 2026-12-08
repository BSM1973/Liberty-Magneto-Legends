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
 juce::ColourGradient brushed(c.brighter(.22f),r.getX(),r.getY(),c.darker(.65f),r.getX(),r.getBottom(),false);brushed.addColour(.08,c.brighter(.45f));brushed.addColour(.22,c.darker(.15f));brushed.addColour(.64,c.darker(.36f));g.setGradientFill(brushed);g.fillRoundedRectangle(r,4);
 g.setColour(c.brighter(.45f));g.drawRoundedRectangle(r.reduced(.7f),4,1);g.setColour(c.darker(.8f));g.drawRoundedRectangle(r.reduced(2),3,1);
 {juce::Graphics::ScopedSaveState save(g);g.reduceClipRegion(r.toNearestInt().reduced(3));g.setColour(juce::Colours::white.withAlpha(.08f));for(int y=int(r.getY())+3;y<r.getBottom();y+=2){g.setColour((y%6==0?juce::Colours::white:juce::Colours::black).withAlpha(y%6==0?.09f:.15f));g.drawHorizontalLine(y,r.getX(),r.getRight());}}
}
inline juce::Point<float> polar(juce::Point<float> p,float r,float a){return p+juce::Point<float>(std::cos(a)*r,std::sin(a)*r);}
inline void wheel(juce::Graphics&g,juce::Point<float> c,float radius,float tapeRadius,float angle,juce::Colour metal,int spokes,bool perforated=false){
 auto circle=[&](float rr){return juce::Rectangle<float>(rr*2,rr*2).withCentre(c);};
 g.setColour(juce::Colour(0xff0a1015));g.fillEllipse(circle(radius));
 g.setGradientFill(juce::ColourGradient(juce::Colour(0xff79604b),c.x,c.y-tapeRadius,juce::Colour(0xff30251e),c.x,c.y+tapeRadius,false));g.fillEllipse(circle(tapeRadius));
 g.setColour(juce::Colour(0xff9a8265).withAlpha(.30f));for(float rr=tapeRadius*.55f;rr<tapeRadius;rr+=2.2f)g.drawEllipse(circle(rr),.4f);
 g.setColour(metal.brighter(.35f));g.drawEllipse(circle(radius*.98f),1.2f);g.setColour(metal.darker(.62f));g.drawEllipse(circle(radius*.935f),1.0f);g.setColour(metal.brighter(.15f));g.drawEllipse(circle(radius*.95f),1.f);g.setColour(metal.darker(.3f));g.drawEllipse(circle(radius*.91f),1.f);
 if(perforated){
  juce::Path disk;disk.addEllipse(circle(radius*.94f));disk.setUsingNonZeroWinding(false);
  for(int i=0;i<spokes;i++){auto pt=polar(c,radius*.57f,angle+float(i)*juce::MathConstants<float>::twoPi/float(spokes));disk.addEllipse(juce::Rectangle<float>(radius*.40f,radius*.40f).withCentre(pt));}
  juce::ColourGradient sheen(metal.brighter(.9f),c.x-radius,c.y-radius,metal.darker(.55f),c.x+radius,c.y+radius,false);sheen.addColour(.42,metal.brighter(.45f));sheen.addColour(.55,metal.darker(.28f));g.setGradientFill(sheen);g.fillPath(disk);
 }else for(int i=0;i<spokes;i++){float a=angle+float(i)*juce::MathConstants<float>::twoPi/float(spokes);juce::Path p;p.startNewSubPath(polar(c,radius*.14f,a-.3f));p.quadraticTo(polar(c,radius*.56f,a-.12f),polar(c,radius*.91f,a-.55f));p.lineTo(polar(c,radius*.92f,a+.12f));p.quadraticTo(polar(c,radius*.56f,a+.35f),polar(c,radius*.14f,a+.3f));p.closeSubPath();juce::ColourGradient shine(metal.brighter(.9f),polar(c,radius*.8f,a-.45f),metal.darker(.72f),polar(c,radius*.8f,a+.32f),false);shine.addColour(.35,metal.brighter(.5f));shine.addColour(.52,metal.darker(.3f));g.setGradientFill(shine);g.fillPath(p);}
 g.setGradientFill(juce::ColourGradient(metal.brighter(.6f),c.x,c.y-radius*.17f,metal.darker(.8f),c.x,c.y+radius*.17f,false));g.fillEllipse(circle(radius*.22f));g.setColour(juce::Colour(0xff151b20));g.fillEllipse(circle(radius*.10f));g.setColour(metal.brighter(.8f));g.drawLine(juce::Line<float>(polar(c,radius*.09f,angle),polar(c,radius*.09f,angle+juce::MathConstants<float>::pi)),1.5f);
}
inline juce::Point<float> tangentDown(juce::Point<float> c,float r,juce::Point<float> guide,bool left){
 auto v=guide-c;float d=std::sqrt(v.x*v.x+v.y*v.y);if(d<=r)return {c.x,c.y+r};float a=std::atan2(v.y,v.x)+(left?1.f:-1.f)*std::acos(r/d);return polar(c,r,a);
}
inline void reelPlate(juce::Graphics&g,juce::Rectangle<float> r,transport::Frame f,int variant){
 if(r.getWidth()<20||r.getHeight()<20)return;auto style=rack::profile(variant);auto art=rack::artwork(variant);auto metal=juce::Colour(style.metal);metallic(g,r,metal.darker(.48f));
 float sd=juce::jlimit(3.f,7.f,r.getHeight()*.04f);for(float x:{r.getX()+sd,r.getRight()-sd})for(float y:{r.getY()+sd,r.getBottom()-sd})screw(g,{x,y},sd,metal);
 auto inner=r.reduced(r.getWidth()*.045f,r.getHeight()*.13f);g.setColour(juce::Colour(0xff10191f));g.fillRoundedRectangle(inner,5);g.setColour(juce::Colour(0xff03080d));g.drawRoundedRectangle(inner.reduced(2),4,2.f);g.setColour(metal);g.drawRoundedRectangle(inner,5,1.3f);{juce::Graphics::ScopedSaveState clip(g);g.reduceClipRegion(inner.toNearestInt().reduced(4));g.setColour(juce::Colours::white.withAlpha(.045f));for(int y=int(inner.getY())+4;y<int(inner.getBottom());y+=3)g.drawHorizontalLine(y,inner.getX(),inner.getRight());}
 float radius=juce::jmin(inner.getHeight()*.425f,inner.getWidth()*.185f)*art.reelScale;auto c1=juce::Point<float>(inner.getCentreX()-inner.getWidth()*art.spacing,inner.getY()+inner.getHeight()*.44f),c2=juce::Point<float>(inner.getCentreX()+inner.getWidth()*art.spacing,c1.y);
 float r1=radius*.87f*float(f.supply/.133),r2=radius*.87f*float(f.takeup/.133);
 auto guide1=juce::Point<float>(inner.getX()+inner.getWidth()*.34f,inner.getBottom()-5),guide2=juce::Point<float>(inner.getX()+inner.getWidth()*.66f,guide1.y);
 auto left=tangentDown(c1,r1,guide1,true),right=tangentDown(c2,r2,guide2,false);
 juce::Path tape;tape.startNewSubPath(left);tape.lineTo(guide1);tape.lineTo(guide2);tape.lineTo(right);g.setColour(juce::Colour(0xff9e7450));g.strokePath(tape,juce::PathStrokeType(2.f));
 wheel(g,c1,radius,r1,float(f.a),metal,style.spokes,style.perforated);wheel(g,c2,radius,r2,float(f.b),metal,style.spokes,style.perforated);
 for(auto c:{guide1,guide2}){g.setColour(metal.brighter(.6f));g.fillEllipse(juce::Rectangle<float>(6,6).withCentre(c));}for(int i=2;i<art.guides;i++){auto pt=juce::Point<float>(inner.getCentreX()+(i==2?-1.f:1.f)*inner.getWidth()*.12f,inner.getBottom()-9);screw(g,pt,4,metal);}
 auto head=juce::Rectangle<float>(inner.getWidth()*art.headWidth,inner.getHeight()*.13f).withCentre({inner.getCentreX(),guide1.y-2});metallic(g,head,metal.darker(.6f));for(int i=0;i<4;i++){auto tooth=juce::Rectangle<float>(head.getWidth()*.09f,head.getHeight()*.62f).withCentre({head.getX()+head.getWidth()*(.17f+.22f*i),head.getCentreY()});g.setGradientFill(juce::ColourGradient(metal.brighter(.8f),tooth.getX(),tooth.getY(),metal.darker(.6f),tooth.getRight(),tooth.getY(),false));g.fillRoundedRectangle(tooth,1.f);}
 auto counter=juce::Rectangle<float>(inner.getWidth()*.15f,inner.getHeight()*.17f).withCentre({inner.getCentreX(),inner.getY()+inner.getHeight()*.26f});g.setColour(juce::Colour(0xff0b1115));g.fillRoundedRectangle(counter,2);g.setColour(metal.darker(.25f));g.drawRoundedRectangle(counter,2,.8f);g.setColour(juce::Colour(0xffe6ce9e));g.setFont(juce::jlimit(7.f,13.f,counter.getHeight()*.65f));g.drawText(juce::String::formatted("%03d",int(f.position*999)),counter.toNearestInt(),juce::Justification::centred);
 g.setColour(juce::Colour(0xffe6ce9e));g.setFont(juce::jlimit(7.f,12.f,r.getHeight()*.07f));g.drawText("L I B E R T Y",r.withHeight(r.getHeight()*.12f).reduced(12,0).toNearestInt(),juce::Justification::centredLeft);g.drawText(juce::String::formatted("ML / %02d",variant+1),r.withHeight(r.getHeight()*.12f).reduced(12,0).toNearestInt(),juce::Justification::centredRight);auto bottom=r.toNearestInt().removeFromBottom(juce::jmax(9,int(r.getHeight()*.10f))).reduced(8,0);g.setFont(juce::jlimit(6.f,10.f,float(bottom.getHeight())*.70f));g.drawText(juce::String(style.speed,style.speed<2?3:1)+" IPS",bottom,juce::Justification::centredRight);
}
inline void faceplate(juce::Graphics&g,juce::Rectangle<float>r,transport::Frame f,int id){
 using rack::Kind;auto p=rack::profile(id);
 if(p.kind==Kind::reel){reelPlate(g,r,f,id);return;}
 auto art=rack::artwork(id);auto metal=juce::Colour(p.metal);metallic(g,r,metal.darker(.3f));
 auto q=r.reduced(r.getWidth()*.045f,r.getHeight()*.13f);for(float x:{r.getX()+5,r.getRight()-5})for(float y:{r.getY()+5,r.getBottom()-5})screw(g,{x,y},5,metal);
 g.setColour(juce::Colour(0xff11191e));g.fillRoundedRectangle(q,5);g.setColour(metal);g.drawRoundedRectangle(q,5,1.3f);
 float rad=juce::jmin(q.getHeight()*.33f,q.getWidth()*.12f)*art.reelScale;
 auto c1=juce::Point<float>(q.getCentreX()-q.getWidth()*art.spacing,q.getCentreY()),c2=juce::Point<float>(q.getCentreX()+q.getWidth()*art.spacing,q.getCentreY());
 if(p.kind==Kind::wire||p.kind==Kind::film){
 const bool film=p.kind==Kind::film;float rr=rad*1.1f;
 wheel(g,c1,rr,rr*float(f.supply/.133),float(f.a),metal,film?5:3,film);wheel(g,c2,rr,rr*float(f.takeup/.133),float(f.b),metal,film?5:3,film);
 juce::Path band;band.startNewSubPath(c1.x,c1.y+rr*.65f);band.lineTo(c1.x,q.getBottom()-5);band.lineTo(c2.x,q.getBottom()-5);band.lineTo(c2.x,c2.y+rr*.65f);g.setColour(film?juce::Colour(0xff9f724b):juce::Colour(0xffb5c2c7));g.strokePath(band,juce::PathStrokeType(film?4.f:1.f));
 }else if(p.kind==Kind::cassette){
   auto shell=q.reduced(q.getWidth()*.16f,q.getHeight()*.09f);
   juce::ColourGradient casing(juce::Colour(0xff555d5b),shell.getX(),shell.getY(),juce::Colour(0xff151b20),shell.getX(),shell.getBottom(),false);casing.addColour(.22,juce::Colour(0xff303b3c));g.setGradientFill(casing);g.fillRoundedRectangle(shell,7);g.setColour(metal.brighter(.7f));g.drawRoundedRectangle(shell,7,1.3f);
   auto window=shell.reduced(shell.getWidth()*.12f,shell.getHeight()*.21f);g.setColour(juce::Colour(0xff080f14));g.fillRoundedRectangle(window,5);g.setColour(metal.withAlpha(.65f));g.drawRoundedRectangle(window,5,.9f);
   auto clearWindow=juce::Rectangle<float>(shell.getWidth()*.22f,shell.getHeight()*.25f).withCentre(shell.getCentre());g.setColour(juce::Colour(0xff463d31));g.fillRoundedRectangle(clearWindow,2);g.setColour(metal.darker(.3f));g.drawRoundedRectangle(clearWindow,2,.8f);
   for(int i=1;i<5;i++){float x=clearWindow.getX()+clearWindow.getWidth()*i/5.f;g.drawVerticalLine(int(x),clearWindow.getY()+2,clearWindow.getBottom()-2);}
   auto lower=shell.withTrimmedTop(shell.getHeight()*.80f).reduced(shell.getWidth()*.25f,1);metallic(g,lower,metal.darker(.6f));
   float hub=rad*.78f;
   wheel(g,c1,hub,hub*.88f*float(f.supply/.133),float(f.a),metal,6);wheel(g,c2,hub,hub*.88f*float(f.takeup/.133),float(f.b),metal,6);g.setColour(metal.brighter(.6f));g.drawRoundedRectangle(shell.reduced(3),5,.8f);for(float x:{shell.getX()+6,shell.getRight()-6})for(float y:{shell.getY()+6,shell.getBottom()-6})screw(g,{x,y},4,metal);
   juce::Path tape;tape.startNewSubPath(c1.x,c1.y+rad*.7f);tape.lineTo(c1.x,q.getBottom()-5);tape.lineTo(c2.x,q.getBottom()-5);tape.lineTo(c2.x,c2.y+rad*.5f);g.setColour(juce::Colour(0xffa77e55));g.strokePath(tape,juce::PathStrokeType(1.7f));
 }else if(p.kind==Kind::loop){
   auto path=q.reduced(rad*.7f);g.setColour(juce::Colour(0xff916d4e));g.drawRoundedRectangle(path,rad,2);
   auto block=juce::Rectangle<float>(q.getWidth()*.34f,q.getHeight()*.28f).withCentre({q.getCentreX(),q.getY()+q.getHeight()*.39f});metallic(g,block,metal.darker(.7f));g.setColour(juce::Colour(0xffc7b183));g.setFont(juce::jlimit(7.f,13.f,block.getHeight()*.42f));g.drawText(juce::String::formatted("T / %02d",id-55),block.toNearestInt(),juce::Justification::centred);
   wheel(g,c1,rad,rad*.85f,float(f.a),metal,3);wheel(g,c2,rad*.45f,rad*.35f,float(f.b),metal,3);
   for(auto pt:{juce::Point<float>(path.getX()+rad,path.getBottom()),juce::Point<float>(path.getRight()-rad,path.getBottom())})screw(g,pt,rad*.20f,metal);
   for(int i=0;i<3;i++){auto h=juce::Rectangle<float>(rad*.22f,rad*.38f).withCentre({q.getCentreX()+float(i-1)*rad*.52f,q.getBottom()-rad*.45f});metallic(g,h,metal);}
 }else{
   float rr=rad*1.25f;auto c=juce::Point<float>(q.getX()+q.getWidth()*.38f,q.getCentreY());
   if(p.kind==Kind::drum){for(int i=3;i>0;i--){auto v=c+juce::Point<float>(0,float(i)*rr*.15f);g.setColour(metal.darker(.15f*float(i)));g.fillEllipse(juce::Rectangle<float>(rr*2,rr*2).withCentre(v));g.setColour(metal.brighter(.25f));g.drawEllipse(juce::Rectangle<float>(rr*2,rr*2).withCentre(v),.8f);}}
   wheel(g,c,rr,rr*.84f,float(f.a),metal,5);
   auto guide=juce::Rectangle<float>(rad*.8f,rad*.8f).withCentre(c2);
   g.setGradientFill(juce::ColourGradient(metal.brighter(.8f),guide.getX(),guide.getY(),metal.darker(.6f),guide.getRight(),guide.getBottom(),false));g.fillEllipse(guide);g.setColour(metal.darker(.7f));g.drawEllipse(guide,1.f);
   screw(g,c2,rad*.23f,metal);
   g.setColour(metal.withAlpha(.7f));g.drawLine(c.x+rr*.45f,c.y+rr*.45f,c2.x,c2.y,1.2f);
   auto tag=juce::Rectangle<float>(q.getWidth()*.18f,q.getHeight()*.14f).withCentre({q.getRight()-q.getWidth()*.14f,q.getY()+q.getHeight()*.18f});g.setColour(juce::Colour(0xff0a1116));g.fillRoundedRectangle(tag,2);g.setColour(juce::Colour(0xffdbc795));g.setFont(juce::jlimit(6.f,10.f,tag.getHeight()*.55f));g.drawText(p.kind==Kind::drum?"DRUM":"DISC",tag.toNearestInt(),juce::Justification::centred);
 }
 g.setColour(juce::Colour(0xffe6ce9e));g.setFont(juce::jlimit(7.f,12.f,r.getHeight()*.08f));g.drawText(p.kind==Kind::cassette?"CASSETTE":p.kind==Kind::loop?"TAPE LOOP":p.kind==Kind::drum?"MAGNETIC DRUM":p.kind==Kind::film?"MAGNETIC FILM":p.kind==Kind::wire?"WIRE RECORDER":"MAGNETIC DISC",r.withHeight(r.getHeight()*.13f).reduced(8,0).toNearestInt(),juce::Justification::centredLeft);g.drawText(juce::String::formatted("ML / %02d",id+1),r.withHeight(r.getHeight()*.13f).reduced(8,0).toNearestInt(),juce::Justification::centredRight);
}
class AnalogLook final:public juce::LookAndFeel_V4{
public:
 AnalogLook(){setColour(juce::ComboBox::backgroundColourId,juce::Colour(0xff152131));setColour(juce::ComboBox::outlineColourId,juce::Colour(0xff8e744b));setColour(juce::ComboBox::textColourId,juce::Colour(0xfff4ead6));setColour(juce::TextButton::buttonColourId,juce::Colour(0xff192434));setColour(juce::TextButton::buttonOnColourId,juce::Colour(0xff685134));setColour(juce::TextButton::textColourOffId,juce::Colour(0xfff4ead6));setColour(juce::TextButton::textColourOnId,juce::Colour(0xfff4ead6));}
 void drawButtonBackground(juce::Graphics& g,juce::Button& b,const juce::Colour& base,bool hovered,bool down) override {
   auto r=b.getLocalBounds().toFloat().reduced(.6f);if(r.isEmpty())return;
   bool on=b.getToggleState();bool nav=bool(b.getProperties().getWithDefault("navTab",false));
   auto top=on?juce::Colour(0xff624c32):base.brighter(.22f);auto bottom=on?juce::Colour(0xff30271f):base.darker(.38f);
   if(hovered){top=top.brighter(.13f);bottom=bottom.brighter(.08f);}if(down){top=top.darker(.22f);bottom=bottom.darker(.15f);}
   juce::ColourGradient gradient(top,r.getX(),r.getY(),bottom,r.getX(),r.getBottom(),false);
   g.setGradientFill(gradient);g.fillRoundedRectangle(r,4.f);
   g.setColour(juce::Colour(0xffb6975c).withAlpha(on?.95f:.48f));g.drawRoundedRectangle(r,4.f,1.f);
   if(on&&nav){g.setColour(juce::Colour(0xffdfbc7d));g.fillRoundedRectangle(r.removeFromBottom(2.4f).reduced(2.f,0.f),1.2f);}
 }
 juce::Font getTextButtonFont(juce::TextButton& b,int height) override {
   return juce::Font(juce::FontOptions(juce::jlimit(8.f,14.f,float(height)*.53f),bool(b.getProperties().getWithDefault("navTab",false))?juce::Font::bold:juce::Font::plain));
 }
 juce::Label* createSliderTextBox(juce::Slider& s) override {
   auto* l=juce::LookAndFeel_V4::createSliderTextBox(s);
   l->setFont(juce::Font(juce::FontOptions(juce::Font::getDefaultSansSerifFontName(),juce::jlimit(9.f,13.f,float(s.getHeight())*.19f),juce::Font::plain)));
   l->setMinimumHorizontalScale(.60f);l->setBorderSize(juce::BorderSize<int>(0));return l;
 }
 void drawButtonText(juce::Graphics&g,juce::TextButton&b,bool highlighted,bool down) override {
   int icon=int(b.getProperties().getWithDefault("transportIcon",0));
   if(!icon){g.setColour(b.findColour(b.getToggleState()?juce::TextButton::textColourOnId:juce::TextButton::textColourOffId).withMultipliedAlpha(b.isEnabled()?1.f:.45f));g.setFont(getTextButtonFont(b,b.getHeight()));auto text=b.getLocalBounds().reduced(3,1);if(bool(b.getProperties().getWithDefault("statusLight",false))){auto led=text.removeFromLeft(juce::jmin(10,text.getWidth()/5)).toFloat();float d=juce::jlimit(3.f,6.f,led.getWidth()*.65f);g.setColour(b.getToggleState()?juce::Colour(0xffefb75c):juce::Colour(0xff59472c));g.fillEllipse(juce::Rectangle<float>(d,d).withCentre(led.getCentre()));g.setColour(b.findColour(b.getToggleState()?juce::TextButton::textColourOnId:juce::TextButton::textColourOffId));}g.drawFittedText(b.getButtonText(),text,juce::Justification::centred,1,.55f);return;}
   auto r=b.getLocalBounds().toFloat();float d=juce::jmin(r.getWidth(),r.getHeight())*.40f;auto centre=r.getCentre();g.setColour(juce::Colour(0xffead9b5).withMultipliedAlpha(b.isEnabled()?1.f:.45f));
   auto triangle=[&](float x,float direction){juce::Path p;p.startNewSubPath(x-direction*d*.36f,centre.y-d*.50f);p.lineTo(x+direction*d*.42f,centre.y);p.lineTo(x-direction*d*.36f,centre.y+d*.50f);p.closeSubPath();g.fillPath(p);};
   if(icon==1||icon==5){float dir=icon==1?-1.f:1.f;triangle(centre.x-d*.37f,dir);triangle(centre.x+d*.37f,dir);}
   else if(icon==2)g.fillRect(juce::Rectangle<float>(d*.85f,d*.85f).withCentre(centre));
   else if(icon==3)triangle(centre.x,1.f);
   else if(icon==4){for(float x:{-.26f,.26f})g.fillRect(juce::Rectangle<float>(d*.23f,d).withCentre({centre.x+x*d,centre.y}));}
   else if(icon==6){g.drawLine(centre.x-d*.65f,centre.y,centre.x+d*.65f,centre.y,1.1f);triangle(centre.x-d*.40f,-1.f);triangle(centre.x+d*.40f,1.f);}
   else if(icon==7){auto lens=juce::Rectangle<float>(d*.85f,d*.85f).withCentre(centre-juce::Point<float>(d*.14f,d*.14f));g.drawEllipse(lens,1.3f);g.drawLine(centre.x+d*.16f,centre.y+d*.16f,centre.x+d*.60f,centre.y+d*.60f,1.4f);}
   else if(icon==8){juce::Path star;star.addStar(centre,5,d*.26f,d*.60f);if(bool(b.getProperties().getWithDefault("isFavourite",false)))g.fillPath(star);else g.strokePath(star,juce::PathStrokeType(1.f));}
   else if(icon==9||icon==10){float dir=icon==9?-1.f:1.f;juce::Path arrow;arrow.startNewSubPath(centre.x-dir*d*.45f,centre.y+d*.42f);arrow.cubicTo(centre.x-dir*d*.63f,centre.y-d*.60f,centre.x+dir*d*.40f,centre.y-d*.65f,centre.x+dir*d*.45f,centre.y-d*.18f);g.strokePath(arrow,juce::PathStrokeType(1.3f));g.drawLine(centre.x+dir*d*.45f,centre.y-d*.18f,centre.x+dir*d*.08f,centre.y-d*.20f,1.3f);g.drawLine(centre.x+dir*d*.45f,centre.y-d*.18f,centre.x+dir*d*.40f,centre.y-d*.55f,1.3f);}

 }
 juce::Font getComboBoxFont(juce::ComboBox& b) override {if(bool(b.getProperties()["rackTitle"]))return juce::Font(juce::FontOptions("Georgia",juce::jlimit(9.f,23.f,float(b.getHeight())*.76f),juce::Font::bold));return juce::LookAndFeel_V4::getComboBoxFont(b);}
 void drawComboBox(juce::Graphics&g,int width,int height,bool down,int x,int y,int w,int h,juce::ComboBox& b) override {
 if(bool(b.getProperties()["rackTitle"])){g.setColour(juce::Colour(0xffb6975c));if(down)g.fillRoundedRectangle(0.f,0.f,float(width),float(height),3.f);return;}
 juce::LookAndFeel_V4::drawComboBox(g,width,height,down,x,y,w,h,b);
 }
 void drawRotarySlider(juce::Graphics&g,int x,int y,int w,int h,float p,float start,float end,juce::Slider&) override{
 float d=float(juce::jmin(w,h))*.78f-3;if(d<=0)return;auto r=juce::Rectangle<float>(d,d).withCentre({float(x)+float(w)*.5f,float(y)+float(h)*.5f});g.setColour(juce::Colour(0xff0b111a));g.fillEllipse(r);g.setColour(juce::Colour(0xffc9a45c));g.drawEllipse(r.reduced(1),1.2f);g.setColour(juce::Colour(0xffad986d));g.drawEllipse(r.reduced(3),.65f);for(int i=0;i<=10;i++){float angle=start+(end-start)*float(i)/10.f-juce::MathConstants<float>::halfPi;g.setColour(juce::Colour(0xffc9a45c).withAlpha(i%5==0?.9f:.45f));g.drawLine(juce::Line<float>(polar(r.getCentre(),d*.43f,angle),polar(r.getCentre(),d*.49f,angle)),i%5==0?1.2f:.7f);}
 auto q=r.reduced(d*.15f);g.setGradientFill(juce::ColourGradient(juce::Colour(0xff66717d),q.getX(),q.getY(),juce::Colour(0xff111a28),q.getRight(),q.getBottom(),false));g.fillEllipse(q);for(int i=0;i<32;i++){float a=float(i)*juce::MathConstants<float>::twoPi/32.f;g.setColour(juce::Colour(0xffc3c4c0).withAlpha(.16f));g.drawLine(juce::Line<float>(polar(r.getCentre(),d*.27f,a),polar(r.getCentre(),d*.34f,a)),.6f);}g.setColour(juce::Colour(0xff9c9587));g.drawEllipse(q.reduced(1),.7f);g.setColour(juce::Colour(0xffead5a9));float a=start+p*(end-start)-juce::MathConstants<float>::halfPi;g.drawLine(juce::Line<float>(polar(r.getCentre(),d*.20f,a),polar(r.getCentre(),d*.37f,a)),1.8f);
}};
}
