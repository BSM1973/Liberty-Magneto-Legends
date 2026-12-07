#include "PluginEditor.h"
#include "UI/Geometry.h"
#include "UI/Meter.h"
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
 float n=magneto::meter::scale(magneto::meter::vuDb(val));
 g.setColour(juce::Colour(0xff633328));g.drawLine(juce::Line<float>(c,point(n,.87f)),1.1f);
 g.setFont(9.f);g.drawText("VU",f.toNearestInt().withTrimmedTop(int(f.getHeight()*.45f)),juce::Justification::centred);
 g.setColour(gold);g.drawRoundedRectangle(r.reduced(.5f),4,1);
}
}
MagnetoEditor::MagnetoEditor(MagnetoProcessor&p):AudioProcessorEditor(p),processor(p){
 setLookAndFeel(&analogLook);
 setResizable(true,true);setResizeLimits(960,600,1920,1200);
 const char* ids[]={"input","mix","width","output"};const char* captions[]={"Entrée","Mixage","Largeur","Sortie"};
 for(int i=0;i<10;i++){auto& b=tabs[size_t(i)];b.setButtonText(juce::String::formatted("%02d  ",i+1)+juce::String::fromUTF8(names[i]));b.setColour(juce::TextButton::buttonColourId,navy);b.setColour(juce::TextButton::buttonOnColourId,juce::Colour(0xff685134));b.setColour(juce::TextButton::textColourOffId,ivory);b.setColour(juce::TextButton::textColourOnId,ivory);b.setClickingTogglesState(false);b.onClick=[this,i]{page=i;for(int j=0;j<10;j++)tabs[size_t(j)].setToggleState(j==i,juce::dontSendNotification);showRack();repaint();};addAndMakeVisible(b);}
 tabs[0].setToggleState(true,juce::dontSendNotification);
 for(int i=0;i<4;i++){auto& k=knobs[size_t(i)];k.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);k.setTextBoxStyle(juce::Slider::TextBoxBelow,false,66,15);k.setColour(juce::Slider::rotarySliderFillColourId,gold);k.setColour(juce::Slider::textBoxTextColourId,ivory);k.setColour(juce::Slider::textBoxOutlineColourId,juce::Colours::transparentBlack);k.setTextValueSuffix(i==0||i==3?" dB":" %");addAndMakeVisible(k);auto& l=labels[size_t(i)];l.setText(juce::String::fromUTF8(captions[i]),juce::dontSendNotification);l.setJustificationType(juce::Justification::centred);l.setColour(juce::Label::textColourId,ivory);addAndMakeVisible(l);attachments[size_t(i)]=std::make_unique<Attachment>(p.parameters,ids[i],k);}
 const char* keys[]={"input","drive","output","mix"};
 for(int i=0;i<8;i++){auto& c=cards[size_t(i)];for(int j=0;j<80;j++)c.machine.addItem(juce::String(magneto::rack::names[size_t(j)].data()),j+1);
 c.modelLink=std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(p.parameters,MagnetoProcessor::slotId(i,"model"),c.machine);
 const char* speeds[]={"0.9375 IPS","1.875 IPS","3.75 IPS","7.5 IPS","15 IPS","30 IPS","60 IPS"};
 for(int j=0;j<7;j++)c.speed.addItem(speeds[j],j+1);
 c.speedLink=std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(p.parameters,MagnetoProcessor::slotId(i,"speed"),c.speed);
 c.power.setButtonText("MARCHE");c.power.setClickingTogglesState(true);c.powerLink=std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(p.parameters,MagnetoProcessor::slotId(i,"active"),c.power);
 addAndMakeVisible(c.machine);addAndMakeVisible(c.speed);addAndMakeVisible(c.power);addAndMakeVisible(c.menu);c.menu.onClick=[this,i]{showSlotMenu(i);};
 for(int j=0;j<4;j++){auto& k=c.controls[size_t(j)];k.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);k.setTextBoxStyle(juce::Slider::TextBoxBelow,false,45,13);k.setTextValueSuffix(j==3?"%":"dB");k.setColour(juce::Slider::textBoxTextColourId,ivory);k.setColour(juce::Slider::textBoxOutlineColourId,juce::Colours::transparentBlack);c.links[size_t(j)]=std::make_unique<Attachment>(p.parameters,MagnetoProcessor::slotId(i,keys[j]),k);addAndMakeVisible(k);}
 c.reels.seek(.15+.07*i);
 }
 for(auto*b:{&play,&stop,&pause,&rewind,&fast})addAndMakeVisible(*b);
 play.onClick=[this]{transportMode=magneto::transport::Mode::play;};stop.onClick=[this]{transportMode=magneto::transport::Mode::stop;};pause.onClick=[this]{transportMode=magneto::transport::Mode::pause;};rewind.onClick=[this]{transportMode=magneto::transport::Mode::rewind;};fast.onClick=[this]{transportMode=magneto::transport::Mode::fastForward;};
 hostSync.setClickingTogglesState(true);syncLink=std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(p.parameters,"host_sync",hostSync);addAndMakeVisible(hostSync);
 preset.addItem(juce::String::fromUTF8("Réglage manuel"),1);
 preset.addItem("Clean Rack",2);preset.addItem("Soft Color",3);preset.addItem("Dry/Wet Color",4);preset.addItem("User Preset",5);preset.setSelectedId(1,juce::dontSendNotification);
 preset.onChange=[this]{loadPreset(preset.getSelectedId());};
 prevPreset.onClick=[this]{preset.setSelectedId(juce::jmax(1,preset.getSelectedId()-1));};
 nextPreset.onClick=[this]{preset.setSelectedId(juce::jmin(5,preset.getSelectedId()+1));};
 savePreset.onClick=[this]{saveUserPreset();};
 snapshotA=p.parameters.copyState();snapshotB=snapshotA.createCopy();
 ab.setButtonText("A / B | A");
 ab.onClick=[this]{if(bankB){snapshotB=processor.parameters.copyState();processor.parameters.replaceState(snapshotA.createCopy());}else{snapshotA=processor.parameters.copyState();processor.parameters.replaceState(snapshotB.createCopy());}bankB=!bankB;ab.setButtonText(bankB?"A / B | B":"A / B | A");preset.setSelectedId(1,juce::dontSendNotification);};
 copyAB.onClick=[this]{auto state=processor.parameters.copyState();snapshotA=state.createCopy();snapshotB=state.createCopy();};
 addAndMakeVisible(preset);for(auto*b:{&prevPreset,&nextPreset,&savePreset,&ab,&copyAB})addAndMakeVisible(*b);
 showRack();setSize(1568,986);lastTick=juce::Time::getMillisecondCounterHiRes();startTimerHz(30);
}
void MagnetoEditor::showRack(){for(auto&c:cards){c.machine.setVisible(page==0);c.speed.setVisible(page==0);c.power.setVisible(page==0);c.menu.setVisible(page==0);for(auto&k:c.controls)k.setVisible(page==0);}}
void MagnetoEditor::timerCallback(){double now=juce::Time::getMillisecondCounterHiRes(),dt=(now-lastTick)*.001;lastTick=now;bool free=!hostSync.getToggleState();for(auto*b:{&play,&stop,&pause,&rewind,&fast})b->setEnabled(free);const double speedValues[]={.9375,1.875,3.75,7.5,15,30,60};for(auto&c:cards){int idx=juce::jlimit(0,6,c.speed.getSelectedItemIndex());c.reels.speed(speedValues[idx]);c.reels.mode(magneto::transport::effectiveMode(c.power.getToggleState(),hostSync.getToggleState(),processor.hostTransport(),transportMode));c.reels.advance(dt);c.power.setButtonText(c.power.getToggleState()?"MARCHE":juce::String::fromUTF8("ARRÊT"));}for(int j=0;j<8;j++)for(int k=0;k<2;k++)slotVu[size_t(j)][size_t(k)]=magneto::meter::follow(slotVu[size_t(j)][size_t(k)],processor.slotMeter(j,k==1),dt);if(page==0)repaint(rect(magneto::ui::layout(getWidth(),getHeight())[3]));for(int i=0;i<4;i++){float target=processor.meter(i%2,i>=2);vu[size_t(i)]=magneto::meter::follow(vu[size_t(i)],target,dt);}repaint(rect(magneto::ui::layout(getWidth(),getHeight())[4]));}
void MagnetoEditor::paint(juce::Graphics&g){
 g.fillAll(juce::Colour(0xff080f1d));auto a=magneto::ui::layout(getWidth(),getHeight());auto header=rect(a[0]),content=rect(a[3]),master=rect(a[4]);
 panel(g,header);panel(g,content);panel(g,master);
 g.setColour(gold);auto text=header.reduced(18,6);text=text.removeFromLeft(int(text.getWidth()*.43f));g.setFont(12.f);g.drawText("LIBERTY MUSIC SOFTWARE",text.removeFromTop(17),juce::Justification::centredLeft);
 g.setFont(juce::Font(juce::FontOptions("Georgia",juce::jlimit(20.f,35.f,float(header.getHeight())*.4f),juce::Font::bold)));g.drawText("MAGNETO LEGENDS",text.removeFromTop(juce::jmax(20,text.getHeight()-17)),juce::Justification::centredLeft);
 g.setFont(12.f);g.drawText("Vintage Soul. Modern Power.",text,juce::Justification::centredLeft);
 g.setFont(10.f);auto label=header.withTrimmedLeft(int(header.getWidth()*.45f)).reduced(3);g.drawText(juce::String::fromUTF8("PRÉRÉGLAGE GLOBAL"),label.removeFromTop(19),juce::Justification::centredLeft);
 g.setFont(14.f);g.drawText(juce::String::fromUTF8(names[page])+"   |   QA — DSP PROVISOIRE",rect(a[2]),juce::Justification::centredLeft);
 if(page==0){
 const char* labels[]={"ENTRÉE","DRIVE","SORTIE","MIXAGE"};
 for(int i=0;i<8;i++){auto& c=cards[size_t(i)];auto card=rect(magneto::ui::slot(a[3],i));panel(g,card);auto q=card.reduced(7);q.removeFromTop(juce::jmax(24,int(card.getHeight()*.12f)));auto bottom=q.removeFromBottom(juce::jmax(20,int(card.getHeight()*.10f)));auto ctl=q.removeFromBottom(juce::jmax(56,int(card.getHeight()*.25f)));int id=juce::jlimit(0,79,c.machine.getSelectedItemIndex());magneto::ui::faceplate(g,q.toFloat().reduced(2),c.reels.frame(),id);
 auto meters=ctl.removeFromLeft(int(ctl.getWidth()*.40f));int mw=meters.getWidth()/2;for(int k=0;k<2;k++){auto b=meters.removeFromLeft(mw).reduced(2);auto cap=b.removeFromBottom(14);vuMeter(g,b.toFloat().withHeight(float(b.getHeight())*.7f),slotVu[size_t(i)][size_t(k)]);g.setColour(ivory);g.setFont(juce::jmin(10.f,float(cap.getHeight())*.7f));g.drawText(k==0?juce::String::fromUTF8("ENTRÉE"):"SORTIE",cap,juce::Justification::centred);}
 for(int j=0;j<4;j++){int x=ctl.getX()+ctl.getWidth()*j/4;int right=ctl.getX()+ctl.getWidth()*(j+1)/4;g.setColour(ivory);g.setFont(juce::jlimit(7.f,10.f,float(ctl.getHeight())*.15f));g.drawText(juce::String::fromUTF8(labels[j]),juce::Rectangle<int>(x,ctl.getBottom()-12,right-x,12),juce::Justification::centred);}
 g.setColour(gold);g.setFont(10.f);g.drawText(juce::String::formatted("%02d",i+1),card.reduced(7).removeFromTop(22).removeFromLeft(22),juce::Justification::centred);
 }
 }else{
 g.setColour(gold);g.setFont(24.f);g.drawText(juce::String::fromUTF8(names[page]),content.reduced(20).removeFromTop(40),juce::Justification::centredLeft);
 g.setColour(ivory);g.setFont(15.f);g.drawFittedText(juce::String::fromUTF8("Page en développement — seuls le rack et le master sont opérationnels dans cette branche QA."),content.reduced(20).withTrimmedTop(50),juce::Justification::centredTop,3);
 }
 auto m=master.toFloat();g.setColour(gold);g.setFont(juce::Font(juce::FontOptions("Georgia",juce::jmin(24.f,m.getHeight()*.32f),juce::Font::bold)));g.drawText("MASTER",m.withWidth(m.getWidth()*.12f).reduced(8).toNearestInt(),juce::Justification::centredLeft);
 for(int i=0;i<4;i++){float x=(i<2?.12f+i*.073f:.67f+(i-2)*.073f);auto f=juce::Rectangle<float>(m.getX()+m.getWidth()*x,m.getY()+m.getHeight()*.25f,m.getWidth()*.067f,m.getHeight()*.55f);vuMeter(g,f,vu[size_t(i)]);}
}
void MagnetoEditor::resized(){auto a=magneto::ui::layout(getWidth(),getHeight());auto header=rect(a[0]);auto p=header.withTrimmedLeft(int(header.getWidth()*.45f)).reduced(3);p.removeFromTop(22);p=p.withHeight(juce::jmin(34,p.getHeight()));int unit=juce::jmax(18,p.getWidth()/18);prevPreset.setBounds(p.removeFromLeft(unit).reduced(2));preset.setBounds(p.removeFromLeft(unit*7).reduced(2));nextPreset.setBounds(p.removeFromLeft(unit).reduced(2));savePreset.setBounds(p.removeFromLeft(unit*3).reduced(2));ab.setBounds(p.removeFromLeft(unit*3).reduced(2));copyAB.setBounds(p.reduced(2));auto transportArea=rect(a[2]);auto tr=transportArea.removeFromRight(190);hostSync.setBounds(transportArea.removeFromRight(100).reduced(2));for(auto*b:{&rewind,&stop,&play,&pause,&fast})b->setBounds(tr.removeFromLeft(38).reduced(2));for(int i=0;i<8;i++){auto& c=cards[size_t(i)];auto card=rect(magneto::ui::slot(a[3],i));auto q=card.reduced(7);auto top=q.removeFromTop(juce::jmax(24,int(card.getHeight()*.12f)));top.removeFromLeft(24);c.power.setBounds(top.removeFromRight(63).reduced(1));c.machine.setBounds(top.reduced(1));auto bottom=q.removeFromBottom(juce::jmax(20,int(card.getHeight()*.10f)));c.menu.setBounds(bottom.removeFromRight(34).reduced(1));c.speed.setBounds(bottom.removeFromLeft(juce::jmin(120,bottom.getWidth())).reduced(1));auto ctl=q.removeFromBottom(juce::jmax(56,int(card.getHeight()*.25f)));ctl.removeFromLeft(int(ctl.getWidth()*.40f));for(int j=0;j<4;j++){int x=ctl.getX()+ctl.getWidth()*j/4;int right=ctl.getX()+ctl.getWidth()*(j+1)/4;c.controls[size_t(j)].setBounds(x,ctl.getY(),right-x,juce::jmax(10,ctl.getHeight()-12));}}auto t=rect(a[1]);for(int i=0;i<10;i++){int x=t.getX()+t.getWidth()*i/10;int right=t.getX()+t.getWidth()*(i+1)/10;tabs[size_t(i)].setBounds(x,t.getY(),right-x-4,t.getHeight());}auto m=rect(a[4]);for(int i=0;i<4;i++){auto x=m.getX()+int(m.getWidth()*(.285+.093*i));auto w=int(m.getWidth()*.083);auto r=juce::Rectangle<int>(x,m.getY()+2,w,m.getHeight()-4);labels[size_t(i)].setBounds(r.removeFromBottom(15));knobs[size_t(i)].setBounds(r);}}

void MagnetoEditor::setSlotValue(int slot,const char* key,float value){
 if(auto* p=processor.parameters.getParameter(MagnetoProcessor::slotId(slot,key))){p->beginChangeGesture();p->setValueNotifyingHost(p->convertTo0to1(value));p->endChangeGesture();}
}
void MagnetoEditor::copySlot(int from,int to){
 if(from==to||from<0||from>=8||to<0||to>=8)return;
 for(auto* key:{"input","drive","output","mix","model","speed","active"})if(auto* raw=processor.parameters.getRawParameterValue(MagnetoProcessor::slotId(from,key)))setSlotValue(to,key,raw->load());
}
void MagnetoEditor::showSlotMenu(int slot){
 if(slot<0||slot>=8)return;
 juce::PopupMenu menu, duplicate, exchange;
 menu.addItem(1,juce::String::fromUTF8("Réinitialiser les réglages"));
 menu.addItem(2,juce::String::fromUTF8("Désactiver ce magnétophone"));
 menu.addItem(3,juce::String::fromUTF8("Activer ce magnétophone"));
 for(int i=0;i<8;i++)if(i!=slot){duplicate.addItem(100+i,"Slot "+juce::String(i+1));exchange.addItem(200+i,"Slot "+juce::String(i+1));}
 menu.addSubMenu(juce::String::fromUTF8("Dupliquer vers"),duplicate);
 menu.addSubMenu(juce::String::fromUTF8("Permuter avec"),exchange);
 juce::Component::SafePointer<MagnetoEditor> safe(this);
 menu.showMenuAsync(juce::PopupMenu::Options().withTargetComponent(&cards[size_t(slot)].menu),[safe,slot](int result){if(safe!=nullptr&&result!=0)safe->applySlotAction(slot,result);});
}
void MagnetoEditor::applySlotAction(int slot,int action){
 if(slot<0||slot>=8)return;
 if(action==1){setSlotValue(slot,"input",0);setSlotValue(slot,"drive",0);setSlotValue(slot,"output",0);setSlotValue(slot,"mix",100);}
 else if(action==2||action==3)setSlotValue(slot,"active",action==3?1.f:0.f);
 else if(action>=100&&action<108)copySlot(slot,action-100);
 else if(action>=200&&action<208){
  int dest=action-200;if(dest==slot)return;
  const char* keys[]={"input","drive","output","mix","model","speed","active"};
  std::array<float,7> vals{};for(size_t k=0;k<vals.size();k++)vals[k]=processor.parameters.getRawParameterValue(MagnetoProcessor::slotId(dest,keys[k]))->load();
  copySlot(slot,dest);for(size_t k=0;k<vals.size();k++)setSlotValue(slot,keys[k],vals[k]);
 }
 repaint();
}

namespace {
juce::File userPresetFile(){return juce::File::getSpecialLocation(juce::File::userApplicationDataDirectory).getChildFile("Liberty Music Software").getChildFile("Magneto Legends").getChildFile("UserPreset.xml");}
}
void MagnetoEditor::saveUserPreset(){
 auto file=userPresetFile();auto xml=processor.parameters.copyState().createXml();
 if(file.getParentDirectory().createDirectory()&&xml&&xml->writeTo(file)){preset.setSelectedId(5,juce::dontSendNotification);}
 else juce::AlertWindow::showMessageBoxAsync(juce::MessageBoxIconType::WarningIcon,"MAGNETO LEGENDS",juce::String::fromUTF8("Impossible de sauvegarder le préréglage."));
}
void MagnetoEditor::loadUserPreset(){
 auto xml=juce::XmlDocument::parse(userPresetFile());
 if(xml&&xml->hasTagName(processor.parameters.state.getType().toString()))processor.parameters.replaceState(juce::ValueTree::fromXml(*xml));
 else {preset.setSelectedId(1,juce::dontSendNotification);juce::AlertWindow::showMessageBoxAsync(juce::MessageBoxIconType::InfoIcon,"MAGNETO LEGENDS",juce::String::fromUTF8("Aucun préréglage utilisateur valide."));}
}
void MagnetoEditor::loadPreset(int id){
 if(id==1)return;if(id==5){loadUserPreset();return;}if(id<2||id>4)return;
 for(int i=0;i<8;i++){setSlotValue(i,"input",0);setSlotValue(i,"output",0);setSlotValue(i,"drive",i==0?(id==2?0.f:id==3?6.f:12.f):0.f);setSlotValue(i,"mix",id==4?35.f:100.f);setSlotValue(i,"active",i==0?1.f:0.f);}
}
