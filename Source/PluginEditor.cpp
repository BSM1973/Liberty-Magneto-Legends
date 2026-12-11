#include "PluginEditor.h"
#include "Presets/FactoryBank.h"
#include "UI/Geometry.h"
#include "UI/Meter.h"
namespace {
juce::File userPresetFile();
const auto gold=juce::Colour(0xffc9a45c), ivory=juce::Colour(0xfff4ead6), navy=juce::Colour(0xff101b2d);
const char* categories[]={"MULTIPISTES PROFESSIONNELS",u8"MAGN\u00c9TOPHONES DE MASTERING",u8"MAGN\u00c9TOPHONES \u00c0 LAMPES","STUDIOS DE PROJET",u8"MAGN\u00c9TOPHONES HI-FI",u8"PORTABLES, RADIO ET CIN\u00c9MA","CASSETTES ET QUATRE-PISTES",u8"\u00c9CHOS \u00c0 BANDE",u8"ARCHIVES MAGN\u00c9TIQUES",u8"BANDE EXP\u00c9RIMENTALE"};
const char* catalogNotes[]={"Collection multipiste de studio.",u8"Collection d\u00e9di\u00e9e au mastering.",u8"Architecture inspir\u00e9e des appareils \u00e0 lampes.","Collection de studio de projet.",u8"Collection de magn\u00e9tophones hi-fi.","Collection portable et de diffusion.",u8"M\u00e9canismes de cassette et quatre-pistes.",u8"M\u00e9canismes de boucle et \u00e9cho.",u8"Archives et supports magn\u00e9tiques.",u8"Cr\u00e9ation sonore exp\u00e9rimentale."};
const char* names[]={"RACK","MACHINES","LABO BANDE","ROUTAGE","MODULATION","ANALYSEURS","LABO PRESETS","INTELLIGENCE","HISTOIRE & SON",u8"R\u00c9GLAGES"};
const char* englishCategories[]={"PROFESSIONAL MULTITRACK","MASTERING RECORDERS","TUBE RECORDERS","PROJECT STUDIOS","HI-FI RECORDERS","PORTABLE, RADIO AND FILM","CASSETTE AND FOUR-TRACK","TAPE ECHO","MAGNETIC ARCHIVES","EXPERIMENTAL TAPE"};
const char* frenchTags[]={"Subtil","Chaleur","Dense", u8"Parall\u00e8le","Texture"};
const char* englishCatalogNotes[]={"Professional studio multitrack collection.","Mastering recorder collection.","Tube recorder inspired designs.","Project studio collection.","Hi-fi tape recorder collection.","Portable and broadcast collection.","Cassette and four-track mechanisms.","Loop and tape echo mechanisms.","Magnetic archives and media.","Experimental sound design."};
const char* englishNames[]={"RACK","MACHINES","TAPE LAB","ROUTING","MODULATION","ANALYZERS","PRESET LAB","ADVISOR","HISTORY","SETTINGS"};
const char* compactNames[]={"RACK","MACHINES","BANDE","ROUTAGE","MOD.","ANALYSE","PRESETS","CONSEIL","HISTOIRE",u8"R\u00c9GLAGES"};
juce::Rectangle<int> rect(magneto::ui::Rect q){return {q.x,q.y,q.w,q.h};}
void panel(juce::Graphics& g,juce::Rectangle<int> r){
 auto f=r.toFloat();g.setGradientFill(juce::ColourGradient(juce::Colour(0xff233040),f.getX(),f.getY(),navy,f.getX(),f.getBottom(),false));g.fillRoundedRectangle(f,4);
 {juce::Graphics::ScopedSaveState keep(g);g.reduceClipRegion(r.reduced(3));g.setColour(juce::Colours::white.withAlpha(.032f));for(int y=r.getY()+3;y<r.getBottom();y+=3)g.drawHorizontalLine(y,float(r.getX()),float(r.getRight()));}
 g.setColour(gold.withAlpha(.75f));g.drawRoundedRectangle(f.reduced(.5f),4,1);if(r.getWidth()>30&&r.getHeight()>20){g.setColour(gold.withAlpha(.25f));g.drawRoundedRectangle(f.reduced(3),3,.7f);}
}
void vuMeter(juce::Graphics&g,juce::Rectangle<float> r,float val){
 if(r.getWidth()<8||r.getHeight()<8)return;
 g.setColour(juce::Colour(0xff080c13));g.fillRoundedRectangle(r,4);
 g.setColour(gold.withAlpha(.8f));g.drawRoundedRectangle(r.reduced(.5f),4,1);
 auto f=r.reduced(3);juce::ColourGradient paper(juce::Colour(0xffd0a76e),f.getX(),f.getY(),juce::Colour(0xffb17b45),f.getX(),f.getBottom(),false);paper.addColour(.42,juce::Colour(0xffffe5ae));g.setGradientFill(paper);g.fillRoundedRectangle(f,2);
 juce::Graphics::ScopedSaveState save(g);g.reduceClipRegion(f.toNearestInt());
 auto pivot=juce::Point<float>(f.getCentreX(),f.getBottom()+f.getHeight()*.28f);
 auto point=[&](float t,float k){float a=-1.05f+t*2.1f;return pivot+juce::Point<float>(std::sin(a)*f.getWidth()*.49f*k,-std::cos(a)*f.getHeight()*1.08f*k);};
 juce::Path arc;for(int i=0;i<=40;i++){auto p=point(float(i)/40,1.f);if(i==0)arc.startNewSubPath(p);else arc.lineTo(p);}g.setColour(juce::Colour(0xff594029));g.strokePath(arc,juce::PathStrokeType(.8f));
 constexpr int labels[]={-20,-10,-7,-5,-3,-2,-1,0,1,2,3};
 for(int i=0;i<11;++i){g.setColour(i>7?juce::Colour(0xffa32922):juce::Colour(0xff594029));g.drawLine(juce::Line<float>(point(i*.1f,.86f),point(i*.1f,1.f)),.7f);if((i==0||i==1||i==3||i==7||i==10)&&f.getWidth()>40){auto p=point(i*.1f,1.10f);g.setFont(juce::jlimit(5.f,9.f,f.getHeight()*.17f));g.drawText(juce::String(labels[i]),juce::Rectangle<float>(16,10).withCentre(p).toNearestInt(),juce::Justification::centred);}}
 g.setColour(juce::Colour(0xff633328));g.setFont(juce::Font(juce::FontOptions("Georgia",juce::jlimit(6.f,14.f,f.getHeight()*.27f),juce::Font::plain)));g.drawText("VU",f.toNearestInt().withTrimmedTop(int(f.getHeight()*.40f)),juce::Justification::centred);
 float n=magneto::meter::scale(magneto::meter::vuDb(val));g.drawLine(juce::Line<float>(pivot,point(n,.92f)),1.0f);

}
}
MagnetoEditor::MagnetoEditor(MagnetoProcessor&p):AudioProcessorEditor(p),processor(p){
 setLookAndFeel(&analogLook);
 masterRouting.addItem(juce::String::fromUTF8(u8"S\u00e9rie"),1);masterRouting.addItem(juce::String::fromUTF8(u8"Parall\u00e8le"),2);
 masterRouting.setTooltip(juce::String::fromUTF8(u8"S\u00e9rie : 1 \u00e0 8. Parall\u00e8le : 1 \u00e0 4 et 5 \u00e0 8, m\u00e9lang\u00e9s \u00e0 parts \u00e9gales."));
 routingLink=std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(p.parameters,"master_routing",masterRouting);
 protect.getProperties().set("statusLight",true);protect.setClickingTogglesState(true);protect.setButtonText(juce::String::fromUTF8(u8"PROT\u00c9GER"));protect.setTooltip(juce::String::fromUTF8(u8"Protection par \u00e9cr\u00eatage des cr\u00eates \u00e9chantillonn\u00e9es \u00e0 0 dBFS, pas un limiteur true peak."));
 protectionLink=std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(p.parameters,"master_protect",protect);
 addAndMakeVisible(masterRouting);addAndMakeVisible(protect);
 setResizable(true,true);setResizeLimits(960,600,1920,1200);
 juce::TextButton* transportButtons[]={&rewind,&stop,&play,&pause,&fast};
 const char* transportNames[]={"Rembobiner",u8"Arr\u00eat","Lecture","Pause","Avance rapide"};
 for(int i=0;i<5;i++){transportButtons[i]->getProperties().set("transportIcon",i+1);transportButtons[i]->setTooltip(juce::String::fromUTF8(transportNames[i]));}
 const char* ids[]={"input","mix","width","output"};const char* captions[]={u8"Entr\u00e9e","Mixage","Largeur","Sortie"};
 for(int i=0;i<10;i++){auto& b=tabs[size_t(i)];b.setButtonText(juce::String::formatted("%02d  ",i+1)+juce::String::fromUTF8(names[i]));b.setTitle(juce::String::fromUTF8(names[i]));b.setTooltip(juce::String::fromUTF8(names[i]));b.getProperties().set("navTab",true);b.setColour(juce::TextButton::buttonColourId,navy);b.setColour(juce::TextButton::buttonOnColourId,juce::Colour(0xff685134));b.setColour(juce::TextButton::textColourOffId,ivory);b.setColour(juce::TextButton::textColourOnId,ivory);b.setClickingTogglesState(false);b.onClick=[this,i]{openBrowser(false);page=i;for(int j=0;j<10;j++)tabs[size_t(j)].setToggleState(j==i,juce::dontSendNotification);showRack();repaint();};addAndMakeVisible(b);}
 tabs[0].setToggleState(true,juce::dontSendNotification);
 for(int i=0;i<4;i++){auto& k=knobs[size_t(i)];k.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);k.setTextBoxStyle(juce::Slider::TextBoxBelow,false,66,15);k.setColour(juce::Slider::rotarySliderFillColourId,gold);k.setColour(juce::Slider::textBoxTextColourId,juce::Colour(0xffdfb86e));k.setColour(juce::Slider::textBoxOutlineColourId,juce::Colours::transparentBlack);k.setTextValueSuffix(i==0||i==3?" dB":" %");addAndMakeVisible(k);auto& l=labels[size_t(i)];l.setText(juce::String::fromUTF8(captions[i]),juce::dontSendNotification);l.setJustificationType(juce::Justification::centred);l.setColour(juce::Label::textColourId,ivory);addAndMakeVisible(l);attachments[size_t(i)]=std::make_unique<Attachment>(p.parameters,ids[i],k);}
 const char* keys[]={"input","drive","output","mix"};
 for(int i=0;i<8;i++){auto& c=cards[size_t(i)];for(int j=0;j<80;j++)c.machine.addItem(juce::String(magneto::rack::names[size_t(j)].data()),j+1);
 c.machine.getProperties().set("rackTitle",true);
 c.modelLink=std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(p.parameters,MagnetoProcessor::slotId(i,"model"),c.machine);
 const char* speeds[]={"0.9375 IPS","1.875 IPS","3.75 IPS","7.5 IPS","15 IPS","30 IPS","60 IPS"};
 for(int j=0;j<7;j++)c.speed.addItem(speeds[j],j+1);
 c.speedLink=std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(p.parameters,MagnetoProcessor::slotId(i,"speed"),c.speed);
 c.power.getProperties().set("statusLight",true);c.power.setColour(juce::TextButton::buttonColourId,juce::Colour(0xff171d26));c.power.setColour(juce::TextButton::buttonOnColourId,juce::Colour(0xff604925));c.power.setColour(juce::TextButton::textColourOffId,ivory);c.power.setColour(juce::TextButton::textColourOnId,ivory);c.power.setButtonText(i==0?"MARCHE":juce::String::fromUTF8(u8"ARR\u00caT"));c.power.setClickingTogglesState(true);c.powerLink=std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(p.parameters,MagnetoProcessor::slotId(i,"active"),c.power);
 addAndMakeVisible(c.machine);addAndMakeVisible(c.speed);addAndMakeVisible(c.power);addAndMakeVisible(c.menu);c.menu.onClick=[this,i]{showSlotMenu(i);};c.edit.setButtonText(juce::String::fromUTF8(u8"\u00c9diter"));c.replace.setButtonText("Swap");c.replace.getProperties().set("transportIcon",6);c.edit.setTooltip(juce::String::fromUTF8(u8"R\u00e9glages disponibles de la machine"));c.replace.setTooltip("Remplacer la machine");c.edit.onClick=[this,i]{showSlotEditor(i);};c.replace.onClick=[this,i]{cards[size_t(i)].machine.showPopup();};addAndMakeVisible(c.edit);addAndMakeVisible(c.replace);
 for(int j=0;j<4;j++){auto& k=c.controls[size_t(j)];k.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);k.setTextBoxStyle(juce::Slider::TextBoxBelow,false,45,13);k.setTextValueSuffix(j==3?"%":"dB");k.setColour(juce::Slider::textBoxTextColourId,juce::Colour(0xffdfb86e));k.setColour(juce::Slider::textBoxOutlineColourId,juce::Colours::transparentBlack);c.links[size_t(j)]=std::make_unique<Attachment>(p.parameters,MagnetoProcessor::slotId(i,keys[j]),k);k.getProperties().set("compactValue",true);addAndMakeVisible(k);}
 c.reels.seek(.15+.07*i);
 }
 for(auto*b:{&play,&stop,&pause,&rewind,&fast})addAndMakeVisible(*b);
 play.onClick=[this]{transportMode=magneto::transport::Mode::play;};stop.onClick=[this]{transportMode=magneto::transport::Mode::stop;};pause.onClick=[this]{transportMode=magneto::transport::Mode::pause;};rewind.onClick=[this]{transportMode=magneto::transport::Mode::rewind;};fast.onClick=[this]{transportMode=magneto::transport::Mode::fastForward;};
 hostSync.setClickingTogglesState(true);syncLink=std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(p.parameters,"host_sync",hostSync);addAndMakeVisible(hostSync);
 readFavourites();refreshPresetList();preset.setSelectedId(1,juce::dontSendNotification);
 presetSearch.setTextToShowWhenEmpty(juce::String::fromUTF8(u8"Rechercher\u2026"),ivory.withAlpha(.6f));
 presetSearch.onTextChange=[this]{refreshPresetList();};addChildComponent(presetSearch);
 searchPreset.setButtonText("Search");searchPreset.getProperties().set("transportIcon",7);searchPreset.setTooltip(juce::String::fromUTF8(u8"Rechercher un pr\u00e9r\u00e9glage"));searchPreset.onClick=[this]{openBrowser(!browserPanel.isVisible());};
 favourite.setButtonText("Favourite");favourite.getProperties().set("transportIcon",8);favourite.setTooltip(juce::String::fromUTF8("Ajouter ou retirer des favoris"));favourite.onClick=[this]{int id=preset.getSelectedId();if(id<2||id>magneto::presets::last)return;favourites[size_t(id)]=!favourites[size_t(id)];saveFavourites();refreshPresetList();};
 undo.setButtonText("Undo");redo.setButtonText("Redo");undo.getProperties().set("transportIcon",9);redo.getProperties().set("transportIcon",10);undo.onClick=[this]{restoreHistory(false);};redo.onClick=[this]{restoreHistory(true);};undo.setTooltip("Annuler une action du rack ou un chargement de preset");redo.setTooltip(juce::String::fromUTF8(u8"R\u00e9tablir une action du rack ou un chargement de preset"));
 active.getProperties().set("statusLight",true);active.setClickingTogglesState(true);activeLink=std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(p.parameters,"master_active",active);
 for(auto*b:{&searchPreset,&favourite,&undo,&redo,&active})addAndMakeVisible(*b);
 preset.onChange=[this]{int id=preset.getSelectedId();if(id>1){checkpoint();loadPreset(id);}favourite.getProperties().set("isFavourite",id>=2&&id<=magneto::presets::last&&favourites[size_t(id)]);favourite.repaint();};
 prevPreset.onClick=[this]{stepPreset(-1);};
 nextPreset.onClick=[this]{stepPreset(1);};
 savePreset.onClick=[this]{openBrowser(true);browserName.grabKeyboardFocus();};
 snapshotA=p.parameters.copyState();snapshotB=snapshotA.createCopy();
 ab.setButtonText("A / B | A");
 ab.onClick=[this]{checkpoint();if(bankB){snapshotB=processor.parameters.copyState();processor.parameters.replaceState(snapshotA.createCopy());}else{snapshotA=processor.parameters.copyState();processor.parameters.replaceState(snapshotB.createCopy());}bankB=!bankB;ab.setButtonText(bankB?"A / B | B":"A / B | A");preset.setSelectedId(1,juce::dontSendNotification);};
 copyAB.onClick=[this]{auto state=processor.parameters.copyState();snapshotA=state.createCopy();snapshotB=state.createCopy();};
 copyAB.setButtonText("A=B");addAndMakeVisible(preset);for(auto*b:{&prevPreset,&nextPreset,&savePreset,&ab,&copyAB})addAndMakeVisible(*b);
 machineSearch.setTextToShowWhenEmpty(juce::String::fromUTF8(u8"Rechercher\u2026"),ivory.withAlpha(.6f));
 machineSearch.onTextChange=[this]{refreshMachines(true);};
 addChildComponent(machineSearch);
 for(int i=0;i<8;i++)machineTarget.addItem("Deck "+juce::String::formatted("%02d",i+1),i+1);
 machineTarget.setSelectedId(1,juce::dontSendNotification);addChildComponent(machineTarget);
 for(int i=0;i<11;i++){auto& b=machineCategories[size_t(i)];b.setButtonText(i==0?"Toutes les machines  80":juce::String::fromUTF8(categories[i-1])+"  08");b.setColour(juce::TextButton::buttonOnColourId,juce::Colour(0xff685134));b.onClick=[this,i]{machineCategory=i-1;refreshMachines(true);};addChildComponent(b);}
 for(int i=0;i<6;i++){auto& b=machineLoad[size_t(i)];b.setButtonText("Charger");b.onClick=[this,i]{int k=machinePage*3+i;if(k>=0&&k<int(machineMatches.size()))loadMachine(machineMatches[size_t(k)]);};addChildComponent(b);}
 for(int i=0;i<80;i++)historyModel.addItem(juce::String(magneto::rack::names[size_t(i)].data()),i+1);
 historyModel.setSelectedId(1,juce::dontSendNotification);historyModel.onChange=[this]{repaint(rect(magneto::ui::layout(getWidth(),getHeight())[3]));};addChildComponent(historyModel);
 for(int i=0;i<6;i++){auto& b=machineHistory[size_t(i)];b.setButtonText("Histoire");b.onClick=[this,i]{int k=machinePage*3+i;if(k>=0&&k<int(machineMatches.size()))openHistory(machineMatches[size_t(k)]);};addChildComponent(b);}
 machinePrev.onClick=[this]{if(machinePage>0){--machinePage;refreshMachines(false);}};
 machineNext.onClick=[this]{if((machinePage+2)*3<int(machineMatches.size())){++machinePage;refreshMachines(false);}};
 addChildComponent(machinePrev);addChildComponent(machineNext);machineScroll.setColour(juce::ScrollBar::thumbColourId,gold.withAlpha(.75f));machineScroll.setSingleStepSize(1);machineScroll.addListener(this);addChildComponent(machineScroll);refreshMachines(true);
 for(int i=0;i<8;i++)labSlot.addItem("Emplacement "+juce::String::formatted("%02d",i+1),i+1);
 labSlot.setSelectedId(1,juce::dontSendNotification);labSlot.onChange=[this]{bindLab();repaint(rect(magneto::ui::layout(getWidth(),getHeight())[3]));};
 const char* labSpeeds[]={"0.9375 IPS","1.875 IPS","3.75 IPS","7.5 IPS","15 IPS","30 IPS","60 IPS"};
 for(int i=0;i<7;i++)labSpeed.addItem(labSpeeds[i],i+1);
 labActive.setClickingTogglesState(true);labActive.getProperties().set("statusLight",true);
 labReplace.onClick=[this]{machineTarget.setSelectedId(labSlot.getSelectedId(),juce::dontSendNotification);page=1;for(int j=0;j<10;j++)tabs[size_t(j)].setToggleState(j==1,juce::dontSendNotification);showRack();repaint();};
 const char* labNames[]={u8"Entr\u00e9e","Drive","Sortie","Mixage"};
 for(int i=0;i<4;i++){auto& k=labKnobs[size_t(i)];k.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);k.setTextBoxStyle(juce::Slider::TextBoxBelow,false,78,20);k.setTextValueSuffix(i==3?" %":" dB");k.setColour(juce::Slider::textBoxTextColourId,gold);auto& l=labLabels[size_t(i)];l.setText(juce::String::fromUTF8(labNames[i]),juce::dontSendNotification);l.setJustificationType(juce::Justification::centred);addChildComponent(k);addChildComponent(l);}
 for(juce::Component* el:std::array<juce::Component*,4>{&labSlot,&labSpeed,&labActive,&labReplace})addChildComponent(el);
 bindLab();
 settingsAnimations.setButtonText(juce::String::fromUTF8(u8"Animations m\u00e9caniques"));settingsProtection.setButtonText("Protection de sortie");
 animationLink=std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(p.parameters,"visual_animations",settingsAnimations);settingsProtectionLink=std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(p.parameters,"master_protect",settingsProtection);addChildComponent(settingsAnimations);addChildComponent(settingsProtection);settingsMagnetic.setButtonText(juce::String::fromUTF8(u8"DSP magn\u00e9tique exp\u00e9rimental"));settingsMagneticLink=std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(p.parameters,"experimental_magnetic",settingsMagnetic);addChildComponent(settingsMagnetic);settingsNoise.setButtonText(juce::String::fromUTF8(u8"Souffle magn\u00e9tique"));settingsNoiseLink=std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(p.parameters,"magnetic_noise",settingsNoise);addChildComponent(settingsNoise);settingsWowLink=std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(p.parameters,"wow_mode",settingsWow);addChildComponent(settingsWow);settingsWowDepth.setSliderStyle(juce::Slider::LinearHorizontal);settingsWowDepth.setTextBoxStyle(juce::Slider::TextBoxRight,false,60,22);settingsWowDepth.setTextValueSuffix(" %");settingsWowDepth.setName("Profondeur Wow & Flutter");settingsWowDepthLink=std::make_unique<Attachment>(p.parameters,"wow_depth",settingsWowDepth);addChildComponent(settingsWowDepth);settingsPersonalityLink=std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(p.parameters,"mechanical_personality",settingsPersonality);addChildComponent(settingsPersonality);for(int i=0;i<5;i++)settingsOversampling.addItem(juce::String(1<<i)+"x",i+1);settingsOversampling.setName(juce::String::fromUTF8(u8"Sur\u00e9chantillonnage magn\u00e9tique (relance audio)"));settingsOversamplingLink=std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(p.parameters,"magnetic_oversampling",settingsOversampling);addChildComponent(settingsOversampling);
 for(int i=0;i<8;i++)presetLabSlot.addItem(juce::String::formatted("%02d",i+1),i+1);
 presetLabSlot.setSelectedId(1,juce::dontSendNotification);presetLabSlot.onChange=[this]{hasLabA=hasLabB=false;listenA.setEnabled(false);listenB.setEnabled(false);morph.setEnabled(false);morph.setValue(0,juce::dontSendNotification);};
 captureA.onClick=[this]{captureLab(false);};captureB.onClick=[this]{captureLab(true);};
 listenA.onClick=[this]{if(hasLabA){checkpoint();applyLabValues(labA);morph.setValue(0,juce::dontSendNotification);}};
 listenB.onClick=[this]{if(hasLabB){checkpoint();applyLabValues(labB);morph.setValue(100,juce::dontSendNotification);}};
 listenA.setEnabled(false);listenB.setEnabled(false);
 for(auto* k:{&morph,&variationIntensity}){k->setSliderStyle(juce::Slider::LinearHorizontal);k->setRange(0,100,1);k->setTextBoxStyle(juce::Slider::TextBoxRight,false,48,20);k->setTextValueSuffix(" %");}
 morph.setEnabled(false);morph.onDragStart=[this]{checkpoint();};morph.onValueChange=[this]{morphLab();};
 variationIntensity.setValue(35,juce::dontSendNotification);lockMix.setButtonText(juce::String::fromUTF8(u8"Verrouiller le m\u00e9lange"));lockMix.setToggleState(true,juce::dontSendNotification);
 variation.setButtonText(juce::String::fromUTF8(u8"G\u00e9n\u00e9rer une variation"));variation.onClick=[this]{varyLab();};
 for(auto* el:std::array<juce::Component*,9>{&presetLabSlot,&captureA,&captureB,&listenA,&listenB,&variation,&lockMix,&morph,&variationIntensity})addChildComponent(el);
 deltaButton.setButtonText(juce::String::fromUTF8(u8"Signal ajout\u00e9 (Delta)"));deltaButton.setClickingTogglesState(true);deltaLink=std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(p.parameters,"monitor_delta",deltaButton);addChildComponent(deltaButton);
 for(int i=0;i<8;i++)advisorSlot.addItem(juce::String::formatted("%02d",i+1),i+1);advisorSlot.setSelectedId(1,juce::dontSendNotification);
 advisorGoal.addItem("Chaleur",1);advisorGoal.addItem("Impact",2);advisorGoal.addItem("Couleur",3);advisorGoal.setSelectedId(1,juce::dontSendNotification);
 auto invalidate=[this]{advice={};for(auto& b:applyAdvice)b.setEnabled(false);repaint();};advisorSlot.onChange=invalidate;advisorGoal.onChange=invalidate;analyzeButton.onClick=[this]{analyzeSignal();};
 for(int i=0;i<3;i++){auto& b=applyAdvice[size_t(i)];b.setButtonText("Appliquer");b.setEnabled(false);b.onClick=[this,i]{applySuggestion(i);};addChildComponent(b);}
 for(auto* el:std::array<juce::Component*,3>{&advisorSlot,&advisorGoal,&analyzeButton})addChildComponent(el);
 routeMode.addItem(juce::String::fromUTF8(u8"S\u00e9rie"),1);routeMode.addItem(juce::String::fromUTF8(u8"Parall\u00e8le"),2);routeModeLink=std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(p.parameters,"master_routing",routeMode);
 for(int i=0;i<8;i++)routeSlot.addItem(juce::String::formatted("%02d",i+1),i+1);routeSlot.setSelectedId(1,juce::dontSendNotification);routeSlot.onChange=[this]{bindRoute();};
 routeActive.setClickingTogglesState(true);routeEdit.setButtonText(juce::String::fromUTF8(u8"\u00c9diter le module"));routeEdit.onClick=[this]{showSlotEditor(routeSlot.getSelectedId()-1);};
 for(auto& k:routeKnobs){k.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);k.setTextBoxStyle(juce::Slider::TextBoxBelow,false,66,18);addChildComponent(k);}
 for(juce::Component* el:std::array<juce::Component*,4>{&routeMode,&routeSlot,&routeActive,&routeEdit})addChildComponent(el);
 for(int i=0;i<2;i++){auto& k=routeGlobal[size_t(i)];k.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);k.setTextBoxStyle(juce::Slider::TextBoxBelow,false,64,16);k.setTextValueSuffix(" %");routeGlobalLinks[size_t(i)]=std::make_unique<Attachment>(p.parameters,i==0?"route_direct":"route_balance",k);addChildComponent(k);}
 const char* shapes[]={"Sinus","Triangle",u8"Carr\u00e9","Dent de scie"};
 for(int i=0;i<4;i++)lfoShape.addItem(juce::String::fromUTF8(shapes[i]),i+1);
 lfoShapeLink=std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(p.parameters,"mod_shape",lfoShape);addChildComponent(lfoShape);
 lfoShape.onChange=[this]{refreshModulationPreview();};refreshModulationPreview();
 for(int i=0;i<2;i++){auto& k=lfoKnobs[size_t(i)];k.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);k.setTextBoxStyle(juce::Slider::TextBoxBelow,false,70,18);k.setTextValueSuffix(i==0?" Hz":" %");lfoLinks[size_t(i)]=std::make_unique<Attachment>(p.parameters,i==0?"mod_rate":"mod_depth",k);addChildComponent(k);}
 for(int i=0;i<8;i++){auto& k=lfoMatrix[size_t(i)];k.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);k.setTextBoxStyle(juce::Slider::TextBoxBelow,false,65,16);k.setTextValueSuffix(" %");lfoMatrixLinks[size_t(i)]=std::make_unique<Attachment>(p.parameters,MagnetoProcessor::slotId(i,"mod_drive"),k);addChildComponent(k);}
 bindRoute();
 // Full French names and contextual help remain available at compact sizes.
 auto describe=[](auto& component,const juce::String& title,const juce::String& tip){component.setTitle(title);component.setTooltip(tip);};
 for(int i=0;i<4;i++){const auto title=juce::String::fromUTF8(captions[i]);describe(knobs[size_t(i)],title,title);}
 const char* controlNames[]={u8"Gain d\u2019entr\u00e9e",u8"Drive magn\u00e9tique","Gain de sortie","Mixage Dry/Wet"};
 for(int i=0;i<8;i++){auto& c=cards[size_t(i)];const auto prefix=juce::String::fromUTF8("Emplacement ")+juce::String(i+1)+" : ";
  describe(c.machine,prefix+"Machine",prefix+juce::String::fromUTF8("Choisir un profil parmi 80 machines"));
  describe(c.speed,prefix+"Vitesse",prefix+juce::String::fromUTF8(u8"Vitesse de bande : animation et profil m\u00e9canique si activ\u00e9"));
  describe(c.power,prefix+"Alimentation",prefix+juce::String::fromUTF8(u8"Activer ou d\u00e9sactiver le traitement de cette machine"));
  describe(c.menu,prefix+"Menu",prefix+juce::String::fromUTF8(u8"Actions et copie des r\u00e9glages"));
  for(int j=0;j<4;j++){auto name=prefix+juce::String::fromUTF8(controlNames[j]);describe(c.controls[size_t(j)],name,name);}
 }
 for(int i=0;i<4;i++){auto name=juce::String::fromUTF8(controlNames[i]);describe(labKnobs[size_t(i)],name,name);}
 describe(hostSync,juce::String::fromUTF8(u8"Synchronisation h\u00f4te"),juce::String::fromUTF8("Synchroniser les animations avec le transport du DAW ; les commandes manuelles ne pilotent pas le DAW."));
 describe(settingsMagnetic,juce::String::fromUTF8(u8"Moteur magn\u00e9tique exp\u00e9rimental"),juce::String::fromUTF8(u8"Activer les profils de coloration Liberty ; mod\u00e8les non mesur\u00e9s sur mat\u00e9riel physique."));
 describe(settingsNoise,juce::String::fromUTF8(u8"Souffle magn\u00e9tique"),juce::String::fromUTF8("Ajouter le souffle propre au profil de coloration."));
 describe(settingsWow,juce::String::fromUTF8("Wow & Flutter"),juce::String::fromUTF8(u8"Activation prise en compte \u00e0 la prochaine pr\u00e9paration audio ; profondeur r\u00e9glable en direct."));
 describe(settingsWowDepth,juce::String::fromUTF8("Profondeur Wow & Flutter"),juce::String::fromUTF8(u8"Intensit\u00e9 de la modulation de vitesse de bande."));
 describe(settingsPersonality,juce::String::fromUTF8(u8"Profils m\u00e9caniques"),juce::String::fromUTF8(u8"Adapter la modulation globale aux machines actives et \u00e0 leur vitesse."));
 describe(settingsOversampling,juce::String::fromUTF8(u8"Sur\u00e9chantillonnage magn\u00e9tique"),juce::String::fromUTF8(u8"1x \u00e0 16x ; relancer le moteur audio. Les facteurs \u00e9lev\u00e9s peuvent d\u00e9passer le budget temps r\u00e9el."));
 describe(preset,juce::String::fromUTF8(u8"Pr\u00e9r\u00e9glage global"),juce::String::fromUTF8(u8"S\u00e9lectionner un pr\u00e9r\u00e9glage d\u2019usine ou charger un fichier utilisateur."));
 initBrowser();languageChoice.addItem(juce::String::fromUTF8(u8"Fran\u00e7ais"),1);languageChoice.addItem("English",2);addChildComponent(languageChoice);languageChoice.onChange=[this]{applyLanguage(languageChoice.getSelectedId()==2,true);};applyLanguage(userPresetFile().getSiblingFile("Language.txt").loadFileAsString().trim()=="en",false);showRack();setSize(1568,986);lastTick=juce::Time::getMillisecondCounterHiRes();startTimerHz(30);
}
void MagnetoEditor::showRack(){refreshModulationPreview();for(auto&c:cards){c.machine.setVisible(page==0);c.speed.setVisible(page==0);c.power.setVisible(page==0);c.menu.setVisible(page==0);c.edit.setVisible(page==0);c.replace.setVisible(page==0);for(auto&k:c.controls)k.setVisible(page==0);}refreshMachines(false);historyModel.setVisible(page==8);bool show=page==2;for(juce::Component* el:std::array<juce::Component*,4>{&labSlot,&labSpeed,&labActive,&labReplace})el->setVisible(show);for(auto& k:labKnobs)k.setVisible(show);for(auto& l:labLabels)l.setVisible(show);settingsAnimations.setVisible(page==9);settingsProtection.setVisible(page==9);settingsMagnetic.setVisible(page==9);settingsNoise.setVisible(page==9);settingsWow.setVisible(page==9);settingsWowDepth.setVisible(page==9);settingsPersonality.setVisible(page==9);settingsOversampling.setVisible(page==9);languageChoice.setVisible(page==9);for(auto* el:std::array<juce::Component*,9>{&presetLabSlot,&captureA,&captureB,&listenA,&listenB,&variation,&lockMix,&morph,&variationIntensity})el->setVisible(page==6);deltaButton.setVisible(page==5);for(auto* el:std::array<juce::Component*,3>{&advisorSlot,&advisorGoal,&analyzeButton})el->setVisible(page==7);for(auto& b:applyAdvice)b.setVisible(page==7);for(juce::Component* el:std::array<juce::Component*,4>{&routeMode,&routeSlot,&routeActive,&routeEdit})el->setVisible(page==3);for(auto& k:routeKnobs)k.setVisible(page==3);for(auto& k:routeGlobal)k.setVisible(page==3);lfoShape.setVisible(page==4);for(auto& k:lfoKnobs)k.setVisible(page==4);for(auto& k:lfoMatrix)k.setVisible(page==4);}
void MagnetoEditor::timerCallback(){double now=juce::Time::getMillisecondCounterHiRes(),dt=(now-lastTick)*.001;lastTick=now;bool free=!hostSync.getToggleState();hostSync.setButtonText(free?"FREE RUN":"HOST SYNC");active.setButtonText(active.getToggleState()?tr("ACTIF","ACTIVE"):"BYPASS");undo.setEnabled(!undoStates.empty());redo.setEnabled(!redoStates.empty());for(auto*b:{&play,&stop,&pause,&rewind,&fast})b->setEnabled(free);advanceVisualTransport(dt);for(int j=0;j<8;j++)for(int k=0;k<2;k++)slotVu[size_t(j)][size_t(k)]=magneto::meter::follow(slotVu[size_t(j)][size_t(k)],processor.slotMeter(j,k==1),dt);if(page==0){auto a=magneto::ui::layout(getWidth(),getHeight());for(int i=0;i<8;i++)repaint(rect(magneto::ui::slot(a[3],i)));}if(page==2)repaint(rect(magneto::ui::layout(getWidth(),getHeight())[3]));if(page==4)refreshModulationPreview();if(page==5){magneto::analysis::Frame f{};if(processor.spectrumFrame(f))spectrumBins=magneto::analysis::spectrum(f);repaint(rect(magneto::ui::layout(getWidth(),getHeight())[3]));}for(int i=0;i<4;i++){float target=processor.meter(i%2,i>=2);vu[size_t(i)]=magneto::meter::follow(vu[size_t(i)],target,dt);}repaint(rect(magneto::ui::layout(getWidth(),getHeight())[4]));}
void MagnetoEditor::paint(juce::Graphics&g){
 g.fillAll(juce::Colour(0xff0a131f));auto a=magneto::ui::layout(getWidth(),getHeight());auto header=rect(a[0]),content=rect(a[3]),master=rect(a[4]);
 panel(g,content);panel(g,master);
 g.setGradientFill(juce::ColourGradient(juce::Colour(0xff202c3b),float(header.getX()),float(header.getY()),juce::Colour(0xff0a1320),float(header.getRight()),float(header.getY()),false));g.fillRect(header);
 g.setColour(gold.withAlpha(.55f));g.drawHorizontalLine(header.getBottom()-1,float(header.getX()),float(header.getRight()));
 g.setColour(gold);auto text=header.reduced(12,6);text=text.removeFromLeft(int(text.getWidth()*.43f));
 auto mark=text.removeFromLeft(juce::jmax(34,int(header.getHeight()*.73f))).toFloat().reduced(5);float d=juce::jmin(mark.getWidth(),mark.getHeight())*.84f;auto logo=juce::Rectangle<float>(d,d).withCentre(mark.getCentre());juce::Path diamond;diamond.startNewSubPath(logo.getCentreX(),logo.getY());diamond.lineTo(logo.getRight(),logo.getCentreY());diamond.lineTo(logo.getCentreX(),logo.getBottom());diamond.lineTo(logo.getX(),logo.getCentreY());diamond.closeSubPath();g.strokePath(diamond,juce::PathStrokeType(1.f));g.setFont(juce::Font(juce::FontOptions("Georgia",d*.68f,juce::Font::plain)));g.drawText("L",logo.toNearestInt(),juce::Justification::centred);
 g.setFont(juce::Font(juce::FontOptions(juce::Font::getDefaultSansSerifFontName(),juce::jlimit(9.f,14.f,float(header.getHeight())*.12f),juce::Font::bold)));g.drawText("LIBERTY MUSIC SOFTWARE",text.removeFromTop(17),juce::Justification::centredLeft);
 g.setFont(juce::Font(juce::FontOptions("Georgia",juce::jlimit(15.f,42.f,float(header.getHeight())*.40f),juce::Font::plain)));g.drawText("MAGNETO LEGENDS",text.removeFromTop(juce::jmax(20,text.getHeight()-17)),juce::Justification::centredLeft);
 g.setFont(juce::Font(juce::FontOptions("Georgia",juce::jlimit(9.f,16.f,float(header.getHeight())*.16f),juce::Font::italic)));g.drawText("Vintage Soul. Modern Power.",text,juce::Justification::centredLeft);
 g.setFont(juce::Font(juce::FontOptions(juce::Font::getDefaultSansSerifFontName(),juce::jlimit(9.f,13.f,float(header.getHeight())*.13f),juce::Font::bold)));auto label=header.withTrimmedLeft(int(header.getWidth()*.45f)).reduced(3);g.drawText(tr(u8"PR\u00c9R\u00c9GLAGE GLOBAL","GLOBAL PRESET"),label.removeFromTop(19),juce::Justification::centredLeft);
 g.setFont(juce::Font(juce::FontOptions(juce::Font::getDefaultSansSerifFontName(),juce::jlimit(9.f,14.f,float(a[2].h)*.36f),juce::Font::bold)));g.drawText((page==0?tr(u8"RACK MAGN\u00c9TIQUE","MAGNETIC RACK"):tr(names[page],englishNames[page]))+tr(u8"   |   80 MACHINES   |   8 EMPLACEMENTS   |   DSP EXP\u00c9RIMENTAL","   |   80 MACHINES   |   8 SLOTS   |   EXPERIMENTAL DSP"),rect(a[2]).withTrimmedRight(300),juce::Justification::centredLeft);
 if(page==0){
 const char* labels[]={u8"ENTR\u00c9E","DRIVE","SORTIE","MIXAGE"};
 for(int i=0;i<8;i++){auto& c=cards[size_t(i)];auto card=rect(magneto::ui::slot(a[3],i));if(!g.clipRegionIntersects(card))continue;panel(g,card);auto q=card.reduced(7);auto titleRow=q.removeFromTop(juce::jmax(24,int(card.getHeight()*.12f)));auto cat=titleRow.withTrimmedLeft(25).withTrimmedRight(65).removeFromTop(juce::jmax(10,titleRow.getHeight()/3));g.setColour(gold);g.setFont(juce::Font(juce::FontOptions(juce::Font::getDefaultSansSerifFontName(),juce::jlimit(7.f,12.f,float(cat.getHeight())*.80f),juce::Font::bold)));g.drawFittedText(tr(categories[juce::jlimit(0,79,c.machine.getSelectedItemIndex())/8],englishCategories[juce::jlimit(0,79,c.machine.getSelectedItemIndex())/8]),cat,juce::Justification::centredLeft,1);auto bottom=q.removeFromBottom(juce::jmax(20,int(card.getHeight()*.10f)));auto ctl=q.removeFromBottom(juce::jmax(56,int(card.getHeight()*.22f)));int id=juce::jlimit(0,79,c.machine.getSelectedItemIndex());magneto::ui::faceplate(g,q.toFloat().reduced(2),c.reels.frame(),id);
 auto meters=ctl.removeFromLeft(int(ctl.getWidth()*.40f));int mw=meters.getWidth()/2;for(int k=0;k<2;k++){auto b=meters.removeFromLeft(mw).reduced(2);auto cap=b.removeFromBottom(14);vuMeter(g,b.toFloat().withSizeKeepingCentre(b.getWidth(),b.getHeight()*.65f),slotVu[size_t(i)][size_t(k)]);g.setColour(ivory);g.setFont(juce::Font(juce::FontOptions(juce::Font::getDefaultSansSerifFontName(),juce::jmin(10.f,float(cap.getHeight())*.75f),juce::Font::bold)));g.drawText(k==0?tr(u8"ENTR\u00c9E","INPUT"):tr("SORTIE","OUTPUT"),cap,juce::Justification::centred);}
 for(int j=0;j<4;j++){int x=ctl.getX()+ctl.getWidth()*j/4;int right=ctl.getX()+ctl.getWidth()*(j+1)/4;g.setColour(ivory);g.setFont(juce::Font(juce::FontOptions(juce::Font::getDefaultSansSerifFontName(),juce::jlimit(8.f,11.f,float(ctl.getHeight())*.17f),juce::Font::bold)));g.drawFittedText(tr(labels[j],std::array<const char*,4>{"INPUT","DRIVE","OUTPUT","MIX"}[size_t(j)]),juce::Rectangle<int>(x,ctl.getBottom()-12,right-x,12),juce::Justification::centred,1,.65f);}
 g.setColour(gold);g.setFont(juce::jlimit(9.f,15.f,float(titleRow.getHeight())*.40f));g.drawText(juce::String::formatted("%02d",i+1),titleRow.removeFromLeft(22),juce::Justification::centred);
 }
 }else if(page==1){paintMachines(g,content);}else if(page==8){paintHistory(g,content);}else if(page==2){paintLab(g,content);}else if(page==9){paintSettings(g,content);}else if(page==6){paintPresetLab(g,content);}else if(page==3){paintRoute(g,content);}else if(page==4){paintModulation(g,content);}else if(page==5){paintAnalyzers(g,content);}else if(page==7){paintAdvisor(g,content);}
 else{
 g.setColour(gold);g.setFont(24.f);g.drawText(juce::String::fromUTF8(names[page]),content.reduced(20).removeFromTop(40),juce::Justification::centredLeft);
 g.setColour(ivory);g.setFont(15.f);g.drawFittedText(juce::String::fromUTF8(u8"Page en d\u00e9veloppement \u2014 seuls le rack et le master sont op\u00e9rationnels dans cette branche QA."),content.reduced(20).withTrimmedTop(50),juce::Justification::centredTop,3);
 }
 auto m=master.toFloat();
 auto part=[&](float x,float y,float w,float h){return juce::Rectangle<float>(m.getX()+m.getWidth()*x,m.getY()+m.getHeight()*y,m.getWidth()*w,m.getHeight()*h);};
 g.setColour(gold);g.setFont(juce::Font(juce::FontOptions("Georgia",juce::jlimit(14.f,29.f,m.getHeight()*.32f),juce::Font::bold)));g.drawFittedText("MASTER",part(.012f,.20f,.105f,.35f).toNearestInt(),juce::Justification::centredLeft,1);
 g.setFont(juce::Font(juce::FontOptions(juce::Font::getDefaultSansSerifFontName(),juce::jlimit(8.f,12.f,m.getHeight()*.13f),juce::Font::bold)));g.drawText(juce::String::fromUTF8(u8"BUS ST\u00c9R\u00c9O"),part(.014f,.57f,.10f,.20f).toNearestInt(),juce::Justification::centredLeft);
 g.drawText(tr(u8"ENTR\u00c9E","INPUT"),part(.12f,.06f,.135f,.16f).toNearestInt(),juce::Justification::centred);
 g.drawText(tr("SORTIE","OUTPUT"),part(.665f,.06f,.135f,.16f).toNearestInt(),juce::Justification::centred);
 g.drawText("Routage",part(.825f,.14f,.095f,.22f).toNearestInt(),juce::Justification::centred);
 for(int i=0;i<4;i++){float x=(i<2?.12f+i*.073f:.665f+(i-2)*.073f);vuMeter(g,part(x,.26f,.061f,.47f),vu[size_t(i)]);g.setColour(ivory);g.setFont(juce::jlimit(7.f,11.f,m.getHeight()*.12f));g.drawText(i%2?"R":"L",part(x,.76f,.061f,.16f).toNearestInt(),juce::Justification::centred);}
 for(float x:{.272f,.652f,.812f}){g.setColour(gold.withAlpha(.35f));g.drawVerticalLine(int(m.getX()+m.getWidth()*x),m.getY()+4,m.getBottom()-4);}
 auto ft=rect(a[5]);g.setColour(gold.withAlpha(.85f));g.setFont(juce::jlimit(7.f,11.f,float(ft.getHeight())*.65f));g.drawText("LIBERTY MUSIC SOFTWARE  x  LEGENDS SERIES",ft,juce::Justification::centredLeft);g.drawText(juce::String::fromUTF8(u8"COLLECTION MAGN\u00c9TIQUE / 01"),ft,juce::Justification::centredRight);

}
void MagnetoEditor::resized(){auto a=magneto::ui::layout(getWidth(),getHeight());auto header=rect(a[0]);auto p=header.withTrimmedLeft(int(header.getWidth()*.44f)).reduced(3);auto searchRow=p.removeFromTop(juce::jmax(16,header.getHeight()/4));presetSearch.setBounds(searchRow.removeFromRight(int(searchRow.getWidth()*.56f)).reduced(1));p=p.withHeight(juce::jmin(44,p.getHeight()));const int units[]={1,8,1,1,2,1,2,1,1,1,2};juce::Component* cs[]={&prevPreset,&preset,&nextPreset,&searchPreset,&savePreset,&favourite,&ab,&copyAB,&undo,&redo,&active};int px=p.getX(),sum=0;for(int i=0;i<11;i++){int left=px+p.getWidth()*sum/21;sum+=units[i];int right=px+p.getWidth()*sum/21;cs[i]->setBounds(left+1,p.getY(),juce::jmax(1,right-left-3),p.getHeight());}auto transportArea=rect(a[2]);int tw=juce::jlimit(24,38,int(transportArea.getHeight()*.9f));int sw=juce::jlimit(65,100,tw*3);hostSync.setBounds(transportArea.removeFromRight(sw).reduced(2));auto transportButtons=transportArea.removeFromRight(tw*5);for(auto*b:{&rewind,&stop,&play,&pause,&fast})b->setBounds(transportButtons.removeFromLeft(tw).reduced(2));for(int i=0;i<8;i++){auto& c=cards[size_t(i)];auto card=rect(magneto::ui::slot(a[3],i));auto q=card.reduced(7);auto top=q.removeFromTop(juce::jmax(24,int(card.getHeight()*.12f)));top.removeFromLeft(24);c.power.setBounds(top.removeFromRight(63).reduced(1));c.machine.setBounds(top.withTrimmedTop(juce::jmax(10,top.getHeight()/3)).reduced(1));auto bottom=q.removeFromBottom(juce::jmax(20,int(card.getHeight()*.10f)));int bw=juce::jmax(20,int(bottom.getWidth()*.105f));c.menu.setBounds(bottom.removeFromRight(bw).reduced(1));c.replace.setBounds(bottom.removeFromRight(bw).reduced(1));c.edit.setBounds(bottom.removeFromRight(int(bottom.getWidth()*.38f)).reduced(1));c.speed.setBounds(bottom.reduced(1));auto ctl=q.removeFromBottom(juce::jmax(56,int(card.getHeight()*.22f)));ctl.removeFromLeft(int(ctl.getWidth()*.40f));for(int j=0;j<4;j++){int x=ctl.getX()+ctl.getWidth()*j/4;int right=ctl.getX()+ctl.getWidth()*(j+1)/4;auto& k=c.controls[size_t(j)];k.setBounds(x,ctl.getY(),right-x,juce::jmax(10,ctl.getHeight()-12));k.setTextBoxStyle(juce::Slider::TextBoxBelow,false,juce::jmax(15,right-x-2),juce::jlimit(10,15,int(ctl.getHeight()*.25f)));}}auto t=rect(a[1]);for(int i=0;i<10;i++){int x=t.getX()+t.getWidth()*i/10;int right=t.getX()+t.getWidth()*(i+1)/10;auto& tab=tabs[size_t(i)];const char* enNames[]={"RACK","MACHINES","TAPE LAB","ROUTING","MODULATION","ANALYZERS","PRESET LAB","ADVISOR","HISTORY","SETTINGS"};const char* enCompact[]={"RACK","MACHINES","TAPE","ROUTING","MOD.","ANALYSIS","PRESETS","ADVICE","HISTORY","SETTINGS"};tab.setButtonText(getWidth()<1280?tr(compactNames[i],enCompact[i]):juce::String::formatted("%02d  ",i+1)+tr(names[i],enNames[i]));tab.setBounds(x,t.getY(),right-x-4,t.getHeight());}auto m=rect(a[4]);for(int i=0;i<4;i++){auto x=m.getX()+int(m.getWidth()*(.285+.091*i));auto w=int(m.getWidth()*.083);auto r=juce::Rectangle<int>(x,m.getY()+2,w,m.getHeight()-4);labels[size_t(i)].setBounds(r.removeFromBottom(juce::jmax(10,int(m.getHeight()*.18f))));knobs[size_t(i)].setBounds(r);knobs[size_t(i)].setTextBoxStyle(juce::Slider::TextBoxBelow,false,juce::jmax(15,juce::jmin(66,r.getWidth()-4)),juce::jlimit(10,15,r.getHeight()/3));}auto part=[&](float x,float y,float w,float h){return juce::Rectangle<int>(m.getX()+int(m.getWidth()*x),m.getY()+int(m.getHeight()*y),int(m.getWidth()*w),int(m.getHeight()*h));};masterRouting.setBounds(part(.824f,.45f,.095f,.30f));protect.setBounds(part(.926f,.40f,.065f,.38f));layoutMachines();layoutLab();layoutSettings();layoutPresetLab();layoutRoute();layoutModulation();layoutAnalyzers();layoutAdvisor();layoutBrowser();}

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
 menu.addItem(1,tr(u8"R\u00e9initialiser les r\u00e9glages","Reset settings"));
 menu.addItem(2,tr(u8"D\u00e9sactiver ce magn\u00e9tophone","Disable this recorder"));
 menu.addItem(3,tr(u8"Activer ce magn\u00e9tophone","Enable this recorder"));
 for(int i=0;i<8;i++)if(i!=slot){duplicate.addItem(100+i,"Slot "+juce::String(i+1));exchange.addItem(200+i,"Slot "+juce::String(i+1));}
 menu.addSubMenu(tr("Dupliquer vers","Duplicate to"),duplicate);
 menu.addSubMenu(tr("Permuter avec","Swap with"),exchange);
 juce::Component::SafePointer<MagnetoEditor> safe(this);
 menu.showMenuAsync(juce::PopupMenu::Options().withTargetComponent(&cards[size_t(slot)].menu),[safe,slot](int result){if(safe!=nullptr&&result!=0)safe->applySlotAction(slot,result);});
}
void MagnetoEditor::applySlotAction(int slot,int action){
 if(slot<0||slot>=8)return;
 checkpoint();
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
 else juce::AlertWindow::showMessageBoxAsync(juce::MessageBoxIconType::WarningIcon,"MAGNETO LEGENDS",juce::String::fromUTF8(u8"Impossible de sauvegarder le pr\u00e9r\u00e9glage."));
}
void MagnetoEditor::loadUserPreset(){
 auto xml=juce::XmlDocument::parse(userPresetFile());
 if(xml&&xml->hasTagName(processor.parameters.state.getType().toString()))processor.parameters.replaceState(juce::ValueTree::fromXml(*xml));
 else {preset.setSelectedId(1,juce::dontSendNotification);juce::AlertWindow::showMessageBoxAsync(juce::MessageBoxIconType::InfoIcon,"MAGNETO LEGENDS",juce::String::fromUTF8(u8"Aucun pr\u00e9r\u00e9glage utilisateur valide."));}
}
void MagnetoEditor::stepPreset(int direction){
 // Manual and legacy UserPreset.xml are not sequential factory presets.
 // Retain explicit access to both through the selector/browser.
 std::vector<int> ids;
 for(int i=0;i<preset.getNumItems();++i){int id=preset.getItemId(i);if((id>=2&&id<=4)||(id>=magneto::presets::first&&id<=magneto::presets::last))ids.push_back(id);}
 if(ids.empty())return;
 auto it=std::find(ids.begin(),ids.end(),preset.getSelectedId());
 const int count=int(ids.size());
 const int index=it==ids.end()?(direction<0?count-1:0):(int(it-ids.begin())+(direction<0?-1:1)+count)%count;
 const int id=ids[size_t(index)];if(id==preset.getSelectedId())return;
 preset.setSelectedId(id,juce::sendNotificationSync);
}
void MagnetoEditor::loadPreset(int id){
 if(id>=magneto::presets::first&&id<=magneto::presets::last){
  auto e=magneto::presets::entry(id-magneto::presets::first);
  auto set=[&](juce::String key,float v){if(auto* p=processor.parameters.getParameter(key)){p->beginChangeGesture();p->setValueNotifyingHost(p->convertTo0to1(v));p->endChangeGesture();}};
  for(int i=0;i<8;i++){setSlotValue(i,"input",0);setSlotValue(i,"drive",0);setSlotValue(i,"output",0);setSlotValue(i,"mix",100);setSlotValue(i,"active",i==0?1.f:0.f);setSlotValue(i,"mod_drive",0);}
  setSlotValue(0,"model",float(e.model));
  const double speeds[]={.9375,1.875,3.75,7.5,15,30,60};auto nominal=magneto::rack::profile(e.model).speed;int closest=0;for(int i=1;i<7;i++)if(std::abs(speeds[i]-nominal)<std::abs(speeds[closest]-nominal))closest=i;
  setSlotValue(0,"speed",float(closest));setSlotValue(0,"input",e.input);setSlotValue(0,"drive",e.drive);setSlotValue(0,"output",e.output);setSlotValue(0,"mix",e.mix);
  set("input",0);set("output",0);set("mix",100);set("width",100);set("master_active",1);set("master_routing",0);set("route_direct",0);set("route_balance",0);set("mod_depth",0);set("mod_rate",.5f);set("mod_shape",0);set("monitor_delta",0);
  return;
 }
 if(id==1)return;if(id==5){loadUserPreset();return;}if(id<2||id>4)return;
 for(int i=0;i<8;i++){setSlotValue(i,"input",0);setSlotValue(i,"output",0);setSlotValue(i,"drive",i==0?(id==2?0.f:id==3?6.f:12.f):0.f);setSlotValue(i,"mix",id==4?35.f:100.f);setSlotValue(i,"active",i==0?1.f:0.f);}
}

namespace {
juce::File favouritesFile(){return userPresetFile().getSiblingFile("Favourites.txt");}
}
void MagnetoEditor::readFavourites(){
 favourites.fill(false);auto data=favouritesFile().loadFileAsString().trim();
 if(data.startsWith("v2:")){auto tokens=juce::StringArray::fromTokens(data.substring(3),",","");for(auto& token:tokens){int id=token.getIntValue();if(id>=2&&id<=magneto::presets::last)favourites[size_t(id)]=true;}}
 else {auto bits=data.getIntValue();for(int i=2;i<=5;i++)favourites[size_t(i)]=(bits&(1<<i))!=0;}
}
void MagnetoEditor::saveFavourites(){
 auto file=favouritesFile();juce::StringArray ids;for(int i=2;i<=magneto::presets::last;i++)if(favourites[size_t(i)])ids.add(juce::String(i));
 if(file.getParentDirectory().createDirectory())file.replaceWithText("v2:"+ids.joinIntoString(","));
}
void MagnetoEditor::refreshPresetList(){
 const char* labels[]={ "", u8"R\u00e9glage manuel","Clean Rack","Soft Color","Dry/Wet Color","User Preset"};
 int old=preset.getSelectedId();auto filter=presetSearch.getText().trim();
 preset.clear(juce::dontSendNotification);
 for(int i=1;i<=magneto::presets::last;i++){
  juce::String name;if(i<=5)name=juce::String::fromUTF8(labels[i]);else {auto e=magneto::presets::entry(i-magneto::presets::first);name=juce::String(magneto::rack::names[size_t(e.model)].data())+" - "+magneto::presets::styles[size_t(e.style)];}
  if(filter.isEmpty()||name.containsIgnoreCase(filter))preset.addItem((favourites[size_t(i)]?juce::String::fromUTF8(u8"\u2605 "):juce::String())+name,i);
 }
 preset.setSelectedId(old,juce::dontSendNotification);favourite.getProperties().set("isFavourite",old>=2&&old<=magneto::presets::last&&favourites[size_t(old)]);favourite.repaint();
}
void MagnetoEditor::checkpoint(){if(undoStates.size()>=32)undoStates.erase(undoStates.begin());undoStates.push_back(processor.parameters.copyState());redoStates.clear();}
void MagnetoEditor::restoreHistory(bool forward){auto& from=forward?redoStates:undoStates;auto& to=forward?undoStates:redoStates;if(from.empty())return;if(to.size()>=32)to.erase(to.begin());to.push_back(processor.parameters.copyState());auto state=from.back();from.pop_back();processor.parameters.replaceState(state.createCopy());preset.setSelectedId(1,juce::dontSendNotification);repaint();}

void MagnetoEditor::advanceVisualTransport(double seconds){const double speedValues[]={.9375,1.875,3.75,7.5,15,30,60};for(auto&c:cards){int idx=juce::jlimit(0,6,c.speed.getSelectedItemIndex());c.reels.speed(speedValues[idx]);c.reels.mode(magneto::transport::effectiveMode(c.power.getToggleState(),hostSync.getToggleState(),processor.hostTransport(),transportMode));if(processor.parameters.getRawParameterValue("visual_animations")->load()>.5f)c.reels.advance(seconds);auto caption=c.power.getToggleState()?tr("MARCHE","ON"):tr(u8"ARR\u00caT","OFF");if(c.power.getButtonText()!=caption)c.power.setButtonText(caption);}}

void MagnetoEditor::showSlotEditor(int slot){
 if(slot<0||slot>=8)return;
 struct Panel final : juce::Component {
  std::array<juce::Slider,4> sliders;
  std::array<juce::Label,4> labels;
  std::array<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>,4> links;
  Panel(MagnetoProcessor& p,int slot){
   const char* keys[]={"input","drive","output","mix"};
   const char* titles[]={u8"Entr\u00e9e","Drive","Sortie","Mixage"};
   for(int i=0;i<4;i++){auto& k=sliders[size_t(i)];k.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);k.setTextBoxStyle(juce::Slider::TextBoxBelow,false,70,20);k.setTextValueSuffix(i==3?" %":" dB");links[size_t(i)]=std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters,MagnetoProcessor::slotId(slot,keys[i]),k);auto& l=labels[size_t(i)];l.setText(juce::String::fromUTF8(titles[i]),juce::dontSendNotification);l.setJustificationType(juce::Justification::centred);addAndMakeVisible(l);addAndMakeVisible(k);}
   setSize(440,145);
  }
  void resized() override {auto r=getLocalBounds().reduced(8);for(int i=0;i<4;i++){auto q=r.removeFromLeft(r.getWidth()/(4-i));labels[size_t(i)].setBounds(q.removeFromTop(20));sliders[size_t(i)].setBounds(q);}}
 };
 if(slotEditorCallout)slotEditorCallout->exitModalState(0);
 slotEditorCallout.reset();slotEditorContent.reset();
 slotEditorContent=std::make_unique<Panel>(processor,slot);
 slotEditorCallout=std::make_unique<juce::CallOutBox>(*slotEditorContent,cards[size_t(slot)].edit.getBounds(),this);
 slotEditorCallout->setVisible(true);
 slotEditorCallout->enterModalState(true,nullptr,false);
}

namespace {
juce::Rectangle<int> catalogContent(int w,int h){return rect(magneto::ui::layout(w,h)[3]).reduced(12);}
juce::Rectangle<int> catalogGrid(int w,int h){auto area=catalogContent(w,h);area.removeFromLeft(area.getWidth()/5+10);area.removeFromRight(18);area.removeFromTop(juce::jmax(32,area.getHeight()/10));area.removeFromBottom(juce::jmax(22,area.getHeight()/16));return area;}
}
juce::Rectangle<int> MagnetoEditor::machineCard(int index) const {
 auto a=catalogGrid(getWidth(),getHeight());int col=index%3,row=index/3;int x=a.getX()+col*a.getWidth()/3,y=a.getY()+row*a.getHeight()/2;
 return juce::Rectangle<int>(x,y,a.getX()+(col+1)*a.getWidth()/3-x,a.getY()+(row+1)*a.getHeight()/2-y).reduced(4);
}
void MagnetoEditor::refreshMachines(bool resetPage){
 if(resetPage)machinePage=0;
 machineMatches.clear();auto query=machineSearch.getText().trim();
 for(int id=0;id<80;id++){if(machineCategory>=0&&id/8!=machineCategory)continue;
 auto name=juce::String(magneto::rack::names[size_t(id)].data());auto category=tr(categories[id/8],englishCategories[id/8]);if(query.isEmpty()||name.containsIgnoreCase(query)||category.containsIgnoreCase(query))machineMatches.push_back(id);}
 int rows=juce::jmax(2,(int(machineMatches.size())+2)/3);machinePage=juce::jlimit(0,rows-2,machinePage);machineScroll.setRangeLimits(0,rows,juce::dontSendNotification);machineScroll.setCurrentRange(machinePage,2,juce::dontSendNotification);
 bool visible=page==1;machineSearch.setVisible(visible);machineTarget.setVisible(visible);
 for(int i=0;i<11;i++){auto& b=machineCategories[size_t(i)];b.setToggleState(i==machineCategory+1,juce::dontSendNotification);b.setVisible(visible);}
 for(int i=0;i<6;i++){bool show=visible&&machinePage*3+i<int(machineMatches.size());machineLoad[size_t(i)].setVisible(show);machineHistory[size_t(i)].setVisible(show);}
 machineScroll.setVisible(visible&&rows>2);machinePrev.setVisible(false);machineNext.setVisible(false);machinePrev.setEnabled(machinePage>0);machineNext.setEnabled((machinePage+2)*3<int(machineMatches.size()));
 repaint(rect(magneto::ui::layout(getWidth(),getHeight())[3]));
}
void MagnetoEditor::layoutMachines(){
 auto area=catalogContent(getWidth(),getHeight());auto left=area.removeFromLeft(area.getWidth()/5);int top=juce::jmax(32,left.getHeight()/9);
 left.removeFromTop(top);int row=juce::jmax(16,left.getHeight()/12);machineSearch.setBounds(left.removeFromTop(row).reduced(2));
 for(auto& b:machineCategories)b.setBounds(left.removeFromTop(row).reduced(2));
 auto head=area.removeFromTop(juce::jmax(32,area.getHeight()/10));machineTarget.setBounds(head.removeFromRight(juce::jmax(80,head.getWidth()/7)).reduced(4,8));
 machineScroll.setBounds(area.removeFromRight(14).reduced(1,3));
 auto foot=area.removeFromBottom(juce::jmax(22,area.getHeight()/16));machineNext.setBounds(foot.removeFromRight(40).reduced(2));machinePrev.setBounds(foot.removeFromRight(40).reduced(2));
 for(int i=0;i<6;i++){auto q=machineCard(i).reduced(6);auto buttons=q.removeFromBottom(juce::jmax(18,q.getHeight()/7));int bw=juce::jmin(85,buttons.getWidth()/2);machineLoad[size_t(i)].setBounds(buttons.removeFromLeft(bw).reduced(1));machineHistory[size_t(i)].setBounds(buttons.removeFromLeft(bw).reduced(1));}
 auto history=catalogContent(getWidth(),getHeight());auto bar=history.removeFromTop(juce::jmax(32,history.getHeight()/10));historyModel.setBounds(bar.removeFromRight(juce::jmax(120,bar.getWidth()/4)).reduced(4,6));
}
void MagnetoEditor::paintMachines(juce::Graphics& g,juce::Rectangle<int> bounds){
 auto area=bounds.reduced(12);auto left=area.removeFromLeft(area.getWidth()/5);
 g.setColour(gold);g.setFont(juce::Font(juce::FontOptions("Georgia",juce::jlimit(15.f,32.f,float(left.getWidth())*.12f),juce::Font::bold)));g.drawFittedText("Machines",left.removeFromTop(juce::jmax(32,left.getHeight()/9)),juce::Justification::centredLeft,1);
 g.setColour(gold.withAlpha(.5f));g.drawVerticalLine(left.getRight()+4,float(bounds.getY()+12),float(bounds.getBottom()-12));
 g.setColour(gold);g.setFont(juce::Font(juce::FontOptions("Georgia",juce::jlimit(18.f,34.f,float(area.getHeight())*.05f),juce::Font::bold)));
 g.drawFittedText(tr("La collection Liberty","The Liberty collection"),area.removeFromTop(juce::jmax(32,area.getHeight()/10)).withTrimmedRight(110).reduced(8,0),juce::Justification::centredLeft,1);
 for(int i=0;i<6;i++){int index=machinePage*3+i;if(index>=int(machineMatches.size()))break;int id=machineMatches[size_t(index)];auto q=machineCard(i);panel(g,q);q=q.reduced(7);q.removeFromBottom(juce::jmax(18,q.getHeight()/7)+2);
 auto info=q.removeFromBottom(juce::jmax(45,int(q.getHeight()*.36f)));magneto::transport::Reels reel;reel.seek(.25);magneto::ui::faceplate(g,q.toFloat(),reel.frame(),id);
 g.setColour(gold);g.setFont(juce::jlimit(8.f,12.f,float(info.getHeight())*.27f));auto p=magneto::rack::profile(id);
 g.drawFittedText(juce::String::formatted("NO. %02d   /   ",id+1)+juce::String(p.speed)+" IPS",info.removeFromTop(juce::jmax(10,info.getHeight()/3)),juce::Justification::centredLeft,1);
 g.setColour(ivory);g.setFont(juce::Font(juce::FontOptions("Georgia",juce::jlimit(10.f,23.f,float(info.getHeight())*.46f),juce::Font::bold)));g.drawFittedText(juce::String(magneto::rack::names[size_t(id)].data()),info.removeFromTop(juce::jmax(13,info.getHeight()/2)),juce::Justification::centredLeft,1);
 g.setFont(juce::jlimit(8.f,12.f,float(info.getHeight())*.60f));g.drawFittedText(tr(catalogNotes[id/8],englishCatalogNotes[id/8]),info,juce::Justification::centredLeft,2,.75f);}
 g.setColour(ivory);g.setFont(12.f);if(machineMatches.empty())g.drawFittedText(tr(u8"Aucun r\u00e9sultat","No results"),catalogGrid(getWidth(),getHeight()),juce::Justification::centred,1);
 auto footer=bounds.reduced(12).removeFromBottom(juce::jmax(22,(bounds.getHeight()-24)/16));footer.removeFromLeft(bounds.getWidth()/5);footer.removeFromRight(85);
 g.drawFittedText(juce::String(int(machineMatches.size()))+" machines   |   "+tr(u8"Rang\u00e9e ","Row ")+juce::String(machinePage+1)+" / "+juce::String(juce::jmax(1,(int(machineMatches.size())+2)/3)),footer,juce::Justification::centredRight,1);
}
void MagnetoEditor::loadMachine(int id){
 if(id<0||id>=80)return;int slot=machineTarget.getSelectedId()-1;if(slot<0||slot>=8)return;
 checkpoint();setSlotValue(slot,"model",float(id));
 const double speeds[]={.9375,1.875,3.75,7.5,15,30,60};auto nominal=magneto::rack::profile(id).speed;int closest=0;for(int i=1;i<7;i++)if(std::abs(speeds[i]-nominal)<std::abs(speeds[closest]-nominal))closest=i;
 setSlotValue(slot,"speed",float(closest));setSlotValue(slot,"active",1.f);
}

void MagnetoEditor::openHistory(int id){
 if(id<0||id>=80)return;historyModel.setSelectedId(id+1,juce::dontSendNotification);
 page=8;for(int j=0;j<10;j++)tabs[size_t(j)].setToggleState(j==8,juce::dontSendNotification);showRack();repaint();
}
void MagnetoEditor::paintHistory(juce::Graphics& g,juce::Rectangle<int> bounds){
 auto area=bounds.reduced(12);int id=juce::jlimit(0,79,historyModel.getSelectedId()-1);auto p=magneto::rack::profile(id);
 auto head=area.removeFromTop(juce::jmax(32,area.getHeight()/10));g.setColour(gold);g.setFont(juce::Font(juce::FontOptions("Georgia",juce::jlimit(14.f,32.f,float(head.getHeight())*.55f),juce::Font::bold)));
 g.drawFittedText(juce::String(magneto::rack::names[size_t(id)].data()),head.withTrimmedRight(juce::jmax(120,head.getWidth()/4)),juce::Justification::centredLeft,1);
 auto left=area.removeFromLeft(area.getWidth()*52/100).reduced(5);panel(g,left);auto image=left.reduced(8).toFloat();float ih=juce::jmin(image.getHeight(),image.getWidth()*.54f);image=image.withSizeKeepingCentre(image.getWidth(),ih);magneto::transport::Reels reels;reels.seek(.25);magneto::ui::faceplate(g,image,reels.frame(),id);
 auto right=area.reduced(12);g.setColour(gold);g.setFont(juce::jlimit(10.f,16.f,float(right.getWidth())*.035f));g.drawFittedText(tr(categories[id/8],englishCategories[id/8]),right.removeFromTop(juce::jmax(24,right.getHeight()/8)),juce::Justification::centredLeft,2);
 g.setColour(ivory);g.setFont(juce::jlimit(12.f,20.f,float(right.getWidth())*.045f));g.drawFittedText(tr(catalogNotes[id/8],englishCatalogNotes[id/8]),right.removeFromTop(right.getHeight()/4),juce::Justification::centredLeft,3);
 g.drawFittedText(tr("Vitesse nominale du profil : ","Nominal profile speed: ")+juce::String(p.speed)+" IPS",right.removeFromTop(right.getHeight()/4),juce::Justification::centredLeft,2);
 const auto& entry=magneto::history::entries[size_t(id)];g.setColour(gold);g.drawFittedText(tr(u8"R\u00e9f\u00e9rence de conception propos\u00e9e : ","Suggested design reference: ")+tr(entry.inspiration,magneto::history::englishEntries[size_t(id)].inspiration),right.removeFromTop(right.getHeight()/3),juce::Justification::centredLeft,3);g.setColour(ivory);g.drawFittedText(tr(u8"Piste d\u2019\u00e9tude : ","Study suggestion: ")+tr(entry.study,magneto::history::englishEntries[size_t(id)].study),right.removeFromTop(right.getHeight()/2),juce::Justification::centredLeft,3);
 g.setColour(ivory.withAlpha(.8f));g.setFont(juce::jlimit(9.f,14.f,float(right.getWidth())*.032f));g.drawFittedText(tr(u8"R\u00e9f\u00e9rences de conception non v\u00e9rifi\u00e9es historiquement. Conseils exploratoires, pas des mesures du mat\u00e9riel. DSP magn\u00e9tique en d\u00e9veloppement.","Design references not historically verified. Exploratory advice, not hardware measurements. Magnetic DSP in development."),right,juce::Justification::centredLeft,5);
}

void MagnetoEditor::scrollBarMoved(juce::ScrollBar* bar,double start){if(bar==&machineScroll){int row=juce::roundToInt(start);if(row!=machinePage){machinePage=row;refreshMachines(false);}}}
void MagnetoEditor::mouseWheelMove(const juce::MouseEvent& event,const juce::MouseWheelDetails& wheel){if(page==1&&catalogGrid(getWidth(),getHeight()).contains(event.getPosition())&&std::abs(wheel.deltaY)>.01f){machinePage+=wheel.deltaY<0?1:-1;refreshMachines(false);return;}juce::AudioProcessorEditor::mouseWheelMove(event,wheel);}

void MagnetoEditor::bindLab(){
 int i=juce::jlimit(0,7,labSlot.getSelectedId()-1);
 const char* keys[]={"input","drive","output","mix"};
 for(int j=0;j<4;j++){labLinks[size_t(j)].reset();labLinks[size_t(j)]=std::make_unique<Attachment>(processor.parameters,MagnetoProcessor::slotId(i,keys[j]),labKnobs[size_t(j)]);}
 labSpeedLink.reset();labSpeedLink=std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(processor.parameters,MagnetoProcessor::slotId(i,"speed"),labSpeed);
 labActiveLink.reset();labActiveLink=std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(processor.parameters,MagnetoProcessor::slotId(i,"active"),labActive);
}
void MagnetoEditor::layoutLab(){
 auto area=rect(magneto::ui::layout(getWidth(),getHeight())[3]).reduced(12);
 auto head=area.removeFromTop(juce::jmax(32,area.getHeight()/9));labReplace.setBounds(head.removeFromRight(juce::jmax(72,head.getWidth()/12)).reduced(3,5));labSlot.setBounds(head.removeFromRight(juce::jmax(115,head.getWidth()/6)).reduced(3,5));
 auto body=area.reduced(5);body.removeFromLeft(body.getWidth()*52/100);
 auto row=body.removeFromTop(juce::jmax(28,body.getHeight()/7));labActive.setBounds(row.removeFromRight(row.getWidth()/3).reduced(3));labSpeed.setBounds(row.removeFromRight(row.getWidth()/2).reduced(3));
 auto knobs=body.removeFromTop(body.getHeight()*55/100).reduced(3);
 for(int i=0;i<4;i++){auto cell=knobs.removeFromLeft(knobs.getWidth()/(4-i));labLabels[size_t(i)].setBounds(cell.removeFromBottom(juce::jmax(18,cell.getHeight()/6)));auto& knob=labKnobs[size_t(i)];auto bounds=cell.reduced(3);knob.setBounds(bounds);knob.setTextBoxStyle(juce::Slider::TextBoxBelow,false,juce::jmax(15,juce::jmin(78,bounds.getWidth()-4)),juce::jlimit(12,20,bounds.getHeight()/3));}
}
void MagnetoEditor::paintLab(juce::Graphics& g,juce::Rectangle<int> bounds){
 auto area=bounds.reduced(12);auto head=area.removeFromTop(juce::jmax(32,area.getHeight()/9));g.setColour(gold);g.setFont(juce::Font(juce::FontOptions("Georgia",juce::jlimit(15.f,32.f,float(head.getHeight())*.50f),juce::Font::bold)));g.drawFittedText(tr("Laboratoire de bande","Tape laboratory"),head.withTrimmedRight(head.getWidth()*35/100),juce::Justification::centredLeft,1);
 auto body=area.reduced(5);auto left=body.removeFromLeft(body.getWidth()*52/100).reduced(4);panel(g,left);panel(g,body.reduced(4));
 int slot=juce::jlimit(0,7,labSlot.getSelectedId()-1);int id=juce::jlimit(0,79,int(processor.parameters.getRawParameterValue(MagnetoProcessor::slotId(slot,"model"))->load()));
 g.setColour(gold);g.setFont(juce::Font(juce::FontOptions("Georgia",juce::jlimit(14.f,26.f,float(left.getWidth())*.055f),juce::Font::bold)));auto image=left.reduced(10);g.drawFittedText(juce::String(magneto::rack::names[size_t(id)].data()),image.removeFromTop(juce::jmax(25,image.getHeight()/8)),juce::Justification::centredLeft,1);
 auto pic=image.toFloat();pic=pic.withSizeKeepingCentre(pic.getWidth(),juce::jmin(pic.getHeight(),pic.getWidth()*.54f));magneto::ui::faceplate(g,pic,cards[size_t(slot)].reels.frame(),id);
 auto note=body.reduced(12);note.removeFromTop(note.getHeight()*67/100);g.setColour(ivory);g.setFont(juce::jlimit(10.f,15.f,float(note.getWidth())*.035f));g.drawFittedText(tr(u8"R\u00e9glages disponibles : gain, saturation provisoire, mixage et vitesse du transport visuel. Formulations, bias, hyst\u00e9r\u00e9sis, \u00e9galisation et modulation seront ajout\u00e9s avec le moteur magn\u00e9tique.","Available settings: gain, drive, mix and visual transport speed. Experimental magnetic profiles are available in settings."),note,juce::Justification::centredLeft,5);
}

void MagnetoEditor::layoutSettings(){auto a=rect(magneto::ui::layout(getWidth(),getHeight())[3]).reduced(12);a.removeFromTop(a.getHeight()/7);auto left=a.removeFromLeft(a.getWidth()/2).reduced(12);auto right=a.reduced(12);left.removeFromTop(50);right.removeFromTop(50);settingsAnimations.setBounds(left.removeFromTop(34));settingsProtection.setBounds(right.removeFromTop(34));settingsMagnetic.setBounds(right.removeFromTop(34));settingsNoise.setBounds(right.removeFromTop(34));settingsOversampling.setBounds(right.removeFromTop(34));settingsWow.setBounds(left.removeFromTop(34));settingsWowDepth.setBounds(left.removeFromTop(34));settingsPersonality.setBounds(left.removeFromTop(34));languageChoice.setBounds(left.removeFromTop(30).reduced(1));}
void MagnetoEditor::paintSettings(juce::Graphics& g,juce::Rectangle<int> bounds){auto a=bounds.reduced(12);g.setColour(gold);g.setFont(juce::Font(juce::FontOptions("Georgia",24.f,juce::Font::bold)));g.drawFittedText(tr(u8"R\u00e9glages g\u00e9n\u00e9raux","General settings"),a.removeFromTop(a.getHeight()/7),juce::Justification::centredLeft,1);auto left=a.removeFromLeft(a.getWidth()/2).reduced(3);panel(g,left);panel(g,a.reduced(3));g.setFont(16.f);g.drawFittedText("Interface",left.reduced(12).removeFromTop(30),juce::Justification::centredLeft,1);g.drawFittedText(tr("Moteur audio","Audio engine"),a.reduced(12).removeFromTop(30),juce::Justification::centredLeft,1);g.setColour(ivory);g.setFont(12.f);auto note=left.reduced(12);note.removeFromTop(227);g.drawFittedText(tr(u8"Fen\u00eatre redimensionnable. Wow & Flutter : relancer le moteur audio apr\u00e8s activation. Profondeur en temps r\u00e9el. Profils m\u00e9caniques : mod\u00e8les, vitesses et dosage des machines actives.","Resizable window. Wow & Flutter: restart audio after enabling. Real-time depth. Mechanical profiles: models, speed and mix of active machines."),note,juce::Justification::centredTop,4);note=a.reduced(12);note.removeFromTop(197);g.drawFittedText(tr(u8"Protection des cr\u00eates \u00e9chantillonn\u00e9es, pas True Peak. DSP magn\u00e9tique : souffle optionnel. Sur\u00e9chantillonnage 1x \u00e0 16x (relance audio). Au-del\u00e0 de 1x : 384 \u00e9chantillons de latence, plus 4 ms si Wow actif. 8x/16x : qualit\u00e9 hors ligne conseill\u00e9e.","Sample peak protection, not true peak. Magnetic DSP: optional hiss. Oversampling 1x to 16x (audio restart). Above 1x: 384 samples latency, plus 4 ms with Wow enabled. 8x/16x recommended offline."),note,juce::Justification::centredTop,4);}

std::array<float,4> MagnetoEditor::readLabValues() const{
 int slot=juce::jlimit(0,7,presetLabSlot.getSelectedId()-1);const char* keys[]={"input","drive","output","mix"};std::array<float,4> v{};
 for(int i=0;i<4;i++)v[size_t(i)]=processor.parameters.getRawParameterValue(MagnetoProcessor::slotId(slot,keys[i]))->load();return v;
}
void MagnetoEditor::applyLabValues(const std::array<float,4>& v){int slot=juce::jlimit(0,7,presetLabSlot.getSelectedId()-1);const char* keys[]={"input","drive","output","mix"};for(int i=0;i<4;i++)setSlotValue(slot,keys[i],v[size_t(i)]);preset.setSelectedId(1,juce::dontSendNotification);repaint();}
void MagnetoEditor::captureLab(bool b){if(b){labB=readLabValues();hasLabB=true;}else{labA=readLabValues();hasLabA=true;}listenA.setEnabled(hasLabA);listenB.setEnabled(hasLabB);morph.setEnabled(hasLabA&&hasLabB);}
void MagnetoEditor::morphLab(){if(!hasLabA||!hasLabB)return;auto v=labA;float t=float(morph.getValue()*.01);for(int i=0;i<4;i++)v[size_t(i)]+=t*(labB[size_t(i)]-v[size_t(i)]);applyLabValues(v);}
void MagnetoEditor::varyLab(){float depth=float(variationIntensity.getValue()*.01);if(depth==0)return;checkpoint();auto v=readLabValues();const float lo[]={-24,0,-24,0},hi[]={24,24,24,100},span[]={6,8,6,25};auto& random=juce::Random::getSystemRandom();for(int i=0;i<4;i++)if(i!=3||!lockMix.getToggleState())v[size_t(i)]=juce::jlimit(lo[i],hi[i],v[size_t(i)]+(random.nextFloat()*2-1)*depth*span[i]);applyLabValues(v);}
void MagnetoEditor::layoutPresetLab(){auto a=rect(magneto::ui::layout(getWidth(),getHeight())[3]).reduced(12);auto title=a.removeFromTop(a.getHeight()/7);presetLabSlot.setBounds(title.removeFromRight(110).reduced(5,8));auto left=a.removeFromLeft(a.getWidth()/2).reduced(12);auto right=a.reduced(12);left.removeFromTop(34);right.removeFromTop(34);auto row=left.removeFromTop(36);auto first=row.removeFromLeft(row.getWidth()/2);captureA.setBounds(first.removeFromLeft(first.getWidth()/2).reduced(2));listenA.setBounds(first.reduced(2));captureB.setBounds(row.removeFromLeft(row.getWidth()/2).reduced(2));listenB.setBounds(row.reduced(2));left.removeFromTop(20);morph.setBounds(left.removeFromTop(34));variationIntensity.setBounds(right.removeFromTop(34));lockMix.setBounds(right.removeFromTop(30));variation.setBounds(right.removeFromTop(36).removeFromLeft(juce::jmin(220,right.getWidth())));}
void MagnetoEditor::paintPresetLab(juce::Graphics& g,juce::Rectangle<int> bounds){auto a=bounds.reduced(12);g.setColour(gold);g.setFont(juce::Font(juce::FontOptions("Georgia",24.f,juce::Font::bold)));g.drawFittedText(tr(u8"Laboratoire de pr\u00e9r\u00e9glages","Preset laboratory"),a.removeFromTop(a.getHeight()/7).withTrimmedRight(120),juce::Justification::centredLeft,1);auto left=a.removeFromLeft(a.getWidth()/2).reduced(3);panel(g,left);panel(g,a.reduced(3));g.setFont(16.f);g.drawFittedText(tr("Interpolation A/B","A/B interpolation"),left.reduced(10).removeFromTop(25),juce::Justification::centredLeft,1);g.drawFittedText(tr(u8"Variation contr\u00f4l\u00e9e","Controlled variation"),a.reduced(10).removeFromTop(25),juce::Justification::centredLeft,1);g.setColour(ivory);g.setFont(12.f);g.drawFittedText(tr(u8"Gain, Drive, sortie et mixage uniquement. Mod\u00e8le, vitesse, activation et routage conserv\u00e9s.","Input, drive, output and mix only. Model, speed, activation and routing retained."),left.reduced(12).removeFromBottom(55),juce::Justification::centredLeft,3);g.drawFittedText(tr(u8"Variations born\u00e9es ; intensit\u00e9 nulle = aucun changement.","Bounded variations; zero intensity means no change."),a.reduced(12).removeFromBottom(55),juce::Justification::centredLeft,3);}

void MagnetoEditor::paintAnalyzers(juce::Graphics& g,juce::Rectangle<int> bounds){
 auto area=bounds.reduced(12);g.setColour(gold);g.setFont(juce::Font(juce::FontOptions("Georgia",24.f,juce::Font::bold)));g.drawFittedText(tr("Analyseurs","Analyzers"),area.removeFromTop(area.getHeight()/7),juce::Justification::centredLeft,1);
 auto left=area.removeFromLeft(area.getWidth()/2).reduced(3);panel(g,left);panel(g,area.reduced(3));auto meters=left.reduced(12);g.setFont(14.f);g.drawFittedText(tr("Niveau efficace","RMS level"),meters.removeFromTop(25),juce::Justification::centredLeft,1);
 for(int y=0;y<2;y++){auto row=meters.removeFromTop(meters.getHeight()/(2-y));for(int x=0;x<2;x++){auto cell=row.removeFromLeft(row.getWidth()/(2-x)).reduced(3);auto text=cell.removeFromBottom(17);vuMeter(g,cell.toFloat(),vu[size_t(y*2+x)]);g.setColour(ivory);g.setFont(12.f);g.drawFittedText((y?tr("Sortie ","Output "):tr(u8"Entr\u00e9e ","Input "))+(x?tr("D","R"):tr("G","L")),text,juce::Justification::centred,1);}}
 auto right=area.reduced(14);g.setColour(gold);g.setFont(16.f);g.drawFittedText(tr(u8"Cr\u00eates de sortie","Output peaks"),right.removeFromTop(26),juce::Justification::centredLeft,1);
 for(int i=0;i<2;i++){auto row=right.removeFromTop(30);float v=processor.peak(i);float db=20.f*std::log10(std::max(v,1.e-6f));g.setColour(ivory);g.setFont(12.f);g.drawText(i?"D":"G",row.removeFromLeft(22),juce::Justification::centred);g.drawFittedText(juce::String(db,1)+" dBFS",row.removeFromRight(90),juce::Justification::centredRight,1);auto track=row.reduced(3,10).toFloat();g.setColour(juce::Colour(0xff0a1420));g.fillRoundedRectangle(track,2);g.setColour(gold);g.fillRoundedRectangle(track.withWidth(track.getWidth()*juce::jlimit(0.f,1.f,(db+60)/60)),2);}
 right.removeFromTop(12);g.setColour(gold);g.setFont(16.f);g.drawFittedText(tr("Image et dynamique","Stereo and dynamics"),right.removeFromTop(24),juce::Justification::centredLeft,1);
 g.setColour(ivory);g.setFont(14.f);g.drawFittedText(tr(u8"Corr\u00e9lation st\u00e9r\u00e9o : ","Stereo correlation: ")+juce::String(processor.stereoCorrelation(),2),right.removeFromTop(28),juce::Justification::centredLeft,1);
 g.drawFittedText(tr(u8"Facteur de cr\u00eate d\u2019entr\u00e9e : ","Input crest factor: ")+juce::String(processor.crest(),1)+" dB",right.removeFromTop(28),juce::Justification::centredLeft,1);
 right.removeFromTop(6);auto graph=right.withTrimmedBottom(34).reduced(3);if(graph.getHeight()>28){g.setColour(gold);g.setFont(12.f);g.drawFittedText(tr(u8"FFT 1024 \u2014 sortie mono","FFT 1024 - mono output"),graph.removeFromTop(18),juce::Justification::centredLeft,1);g.setColour(juce::Colour(0xff09131f));g.fillRect(graph);juce::Path path;for(int i=1;i<=magneto::analysis::N/2;i++){float x=graph.getX()+graph.getWidth()*float(std::log(double(i))/std::log(double(magneto::analysis::N/2)));float db=20.f*std::log10(std::max(spectrumBins[size_t(i)],1.e-6f));float y=graph.getBottom()-graph.getHeight()*juce::jlimit(0.f,1.f,(db+90)/90);if(i==1)path.startNewSubPath(x,y);else path.lineTo(x,y);}g.setColour(gold);g.strokePath(path,juce::PathStrokeType(1.f));}

}

void MagnetoEditor::layoutAnalyzers(){auto a=rect(magneto::ui::layout(getWidth(),getHeight())[3]).reduced(12);a.removeFromTop(a.getHeight()/7);a.removeFromLeft(a.getWidth()/2);deltaButton.setBounds(a.reduced(14).removeFromBottom(30).removeFromLeft(juce::jmin(180,a.getWidth()/2)));}

void MagnetoEditor::analyzeSignal(){float l=processor.meter(0,false),r=processor.meter(1,false);advice=magneto::advisor::analyze(std::max(l,r),processor.crest(),advisorGoal.getSelectedId()-1);for(auto& b:applyAdvice)b.setEnabled(advice.valid);repaint();}
void MagnetoEditor::applySuggestion(int i){if(!advice.valid||i<0||i>2)return;checkpoint();setSlotValue(advisorSlot.getSelectedId()-1,"drive",advice.drive[size_t(i)]);preset.setSelectedId(1,juce::dontSendNotification);repaint();}
void MagnetoEditor::layoutAdvisor(){auto a=rect(magneto::ui::layout(getWidth(),getHeight())[3]).reduced(12);auto title=a.removeFromTop(a.getHeight()/7);advisorSlot.setBounds(title.removeFromRight(110).reduced(5,8));a.removeFromTop(34);auto row=a.removeFromTop(36);advisorGoal.setBounds(row.removeFromLeft(150).reduced(4));analyzeButton.setBounds(row.removeFromLeft(120).reduced(4));a.removeFromTop(50);auto cards=a.removeFromTop(juce::jmin(110,a.getHeight()));for(int i=0;i<3;i++){auto cell=cards.removeFromLeft(cards.getWidth()/(3-i)).reduced(5);applyAdvice[size_t(i)].setBounds(cell.removeFromBottom(28).reduced(6,2));}}
void MagnetoEditor::paintAdvisor(juce::Graphics& g,juce::Rectangle<int> bounds){auto a=bounds.reduced(12);g.setColour(gold);g.setFont(juce::Font(juce::FontOptions("Georgia",24.f,juce::Font::bold)));g.drawFittedText(tr("Intelligence","Advisor"),a.removeFromTop(a.getHeight()/7).withTrimmedRight(120),juce::Justification::centredLeft,1);panel(g,a);g.setFont(16.f);g.drawFittedText(tr("Analyser le dernier bloc audio","Analyze the last audio block"),a.reduced(10).removeFromTop(25),juce::Justification::centredLeft,1);a.removeFromTop(70);g.setColour(ivory);g.setFont(13.f);g.drawFittedText(advice.valid?juce::String(advice.rmsDb,1)+" dBFS RMS (max G/D) | "+juce::String(advice.crest,1)+tr(u8" dB de facteur de cr\u00eate"," dB crest factor"):tr("Analyser un signal suffisamment fort pour obtenir des suggestions.","Analyze a sufficiently strong signal to obtain suggestions."),a.removeFromTop(50).reduced(6),juce::Justification::centredLeft,2);auto cells=a.removeFromTop(juce::jmin(110,a.getHeight()));const char* labels[]={"A - Subtil","B - Musical",u8"C - Cr\u00e9atif"};for(int i=0;i<3;i++){auto box=cells.removeFromLeft(cells.getWidth()/(3-i)).reduced(5);panel(g,box);g.setColour(gold);g.setFont(14.f);g.drawFittedText(tr(labels[i],std::array<const char*,3>{"A - Subtle","B - Musical","C - Creative"}[size_t(i)]),box.removeFromTop(24),juce::Justification::centred,1);g.drawFittedText(advice.valid?juce::String(advice.drive[size_t(i)],1)+" dB Drive":juce::String::fromUTF8(u8"\u2014"),box.removeFromTop(24),juce::Justification::centred,1);}g.setColour(ivory);g.setFont(12.f);g.drawFittedText(tr(u8"R\u00e8gles explicites : niveau sup\u00e9rieur \u00e0 \u221215 dBFS ou facteur de cr\u00eate sup\u00e9rieur \u00e0 12 dB r\u00e9duisent le Drive propos\u00e9. Aucun r\u00e9glage automatique. Mesure du dernier bloc, pas une analyse de piste compl\u00e8te.","Explicit rules: levels above -15 dBFS or crest factor above 12 dB reduce suggested drive. No automatic changes. Last block measurement, not full-track analysis."),a.reduced(8),juce::Justification::centredTop,4);}

void MagnetoEditor::bindRoute(){int i=juce::jlimit(0,7,routeSlot.getSelectedId()-1);routeActiveLink.reset();routeActiveLink=std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(processor.parameters,MagnetoProcessor::slotId(i,"active"),routeActive);
 const char* keys[]={"mix","output"};for(int j=0;j<2;j++){routeLinks[size_t(j)].reset();routeLinks[size_t(j)]=std::make_unique<Attachment>(processor.parameters,MagnetoProcessor::slotId(i,keys[j]),routeKnobs[size_t(j)]);}}
void MagnetoEditor::layoutRoute(){auto a=rect(magneto::ui::layout(getWidth(),getHeight())[3]).reduced(12);a.removeFromTop(a.getHeight()/7);auto left=a.removeFromLeft(a.getWidth()*76/100);auto controls=left.removeFromTop(76);routeMode.setBounds(controls.removeFromLeft(135).removeFromTop(36).reduced(3));for(auto& k:routeGlobal)k.setBounds(controls.removeFromLeft(90).withTrimmedBottom(16).reduced(3));auto right=a.reduced(6);auto row=right.removeFromTop(36);routeSlot.setBounds(row.removeFromLeft(row.getWidth()/2).reduced(2));routeActive.setBounds(row.reduced(2));routeEdit.setBounds(right.removeFromTop(30).reduced(2));for(int i=0;i<2;i++)routeKnobs[size_t(i)].setBounds(right.removeFromLeft(right.getWidth()/(2-i)).removeFromTop(juce::jmin(105,right.getHeight())).reduced(4));}
void MagnetoEditor::paintRoute(juce::Graphics& g,juce::Rectangle<int> bounds){auto a=bounds.reduced(12);g.setColour(gold);g.setFont(juce::Font(juce::FontOptions("Georgia",24.f,juce::Font::bold)));g.drawFittedText(tr("Routage","Routing"),a.removeFromTop(a.getHeight()/7),juce::Justification::centredLeft,1);auto left=a.removeFromLeft(a.getWidth()*76/100);panel(g,left);panel(g,a);auto diagram=left.reduced(12);diagram.removeFromTop(86);diagram=diagram.removeFromTop(juce::jmin(180,diagram.getHeight()));bool parallel=routeMode.getSelectedId()==2;int rows=parallel?2:1,cols=parallel?4:8;for(int row=0;row<rows;row++){auto band=diagram.removeFromTop(diagram.getHeight()/(rows-row));for(int col=0;col<cols;col++){int id=row*cols+col;auto cell=band.removeFromLeft(band.getWidth()/(cols-col));g.setColour(gold.withAlpha(.65f));g.drawHorizontalLine(cell.getCentreY(),float(cell.getX()),float(cell.getRight()));auto box=cell.reduced(3,juce::jmax(2,cell.getHeight()/4));panel(g,box);bool on=processor.parameters.getRawParameterValue(MagnetoProcessor::slotId(id,"active"))->load()>.5f;g.setColour(on?gold:ivory.withAlpha(.55f));g.setFont(10.f);g.drawFittedText(juce::String::formatted("%02d ",id+1)+cards[size_t(id)].machine.getText(),box.reduced(2),juce::Justification::centred,2);}}
 g.setColour(ivory);g.setFont(12.f);g.drawFittedText(parallel?tr(u8"Deux cha\u00eenes 1\u20134 et 5\u20138, balance r\u00e9glable.","Two chains 1-4 and 5-8, adjustable balance."):tr(u8"Cha\u00eene s\u00e9rie 1\u20138.","Serial chain 1-8."),left.reduced(12).removeFromBottom(30),juce::Justification::centredLeft,1);
 for(int i=0;i<2;i++)g.drawFittedText(i==0?tr("Voie directe","Direct path"):"Balance",routeGlobal[size_t(i)].getBounds().withY(routeGlobal[size_t(i)].getBottom()).withHeight(16),juce::Justification::centred,1);
 for(int i=0;i<2;i++)g.drawFittedText(i==0?tr(u8"M\u00e9lange","Mix"):tr("Niveau","Level"),routeKnobs[size_t(i)].getBounds().withY(routeKnobs[size_t(i)].getBottom()).withHeight(18),juce::Justification::centredTop,1);
}

void MagnetoEditor::layoutModulation(){auto a=rect(magneto::ui::layout(getWidth(),getHeight())[3]).reduced(12);a.removeFromTop(a.getHeight()/7);auto left=a.removeFromLeft(a.getWidth()/2).reduced(8);auto right=a.reduced(8);left.removeFromTop(left.getHeight()/2);auto row=left.removeFromTop(juce::jmin(90,left.getHeight())).withTrimmedBottom(18);lfoShape.setBounds(row.removeFromLeft(row.getWidth()/3).removeFromTop(32).reduced(3));for(int i=0;i<2;i++)lfoKnobs[size_t(i)].setBounds(row.removeFromLeft(row.getWidth()/(2-i)).reduced(3));right.removeFromTop(30);for(int y=0;y<2;y++){auto band=right.removeFromTop(juce::jmin(105,right.getHeight()/(2-y)));for(int x=0;x<4;x++)lfoMatrix[size_t(y*4+x)].setBounds(band.removeFromLeft(band.getWidth()/(4-x)).reduced(5,15));}}
juce::Rectangle<int> MagnetoEditor::modulationGraphBounds() const {
 auto a=rect(magneto::ui::layout(getWidth(),getHeight())[3]).reduced(12);
 a.removeFromTop(a.getHeight()/7);auto graph=a.removeFromLeft(a.getWidth()/2).reduced(12);
 graph.removeFromTop(24);return graph.removeFromTop(juce::jmax(20,graph.getHeight()/2-24));
}
void MagnetoEditor::refreshModulationPreview(){
 const int selected=juce::jlimit(0,3,lfoShape.getSelectedId()-1);
 if(selected==modulationPreviewShape)return;
 modulationPreviewShape=selected;
 if(page==4)repaint(modulationGraphBounds().expanded(2));
}
void MagnetoEditor::paintModulation(juce::Graphics& g,juce::Rectangle<int> bounds){auto a=bounds.reduced(12);g.setColour(gold);g.setFont(juce::Font(juce::FontOptions("Georgia",24.f,juce::Font::bold)));g.drawFittedText("Modulation",a.removeFromTop(a.getHeight()/7),juce::Justification::centredLeft,1);auto left=a.removeFromLeft(a.getWidth()/2);panel(g,left);panel(g,a);auto graph=left.reduced(12);g.setFont(14.f);g.drawFittedText(tr(u8"Oscillateur basse fr\u00e9quence","Low frequency oscillator"),graph.removeFromTop(24),juce::Justification::centredLeft,1);graph=modulationGraphBounds();g.setColour(juce::Colour(0xff0a1420));g.fillRoundedRectangle(graph.toFloat(),4);g.setColour(gold.withAlpha(.4f));g.drawHorizontalLine(graph.getCentreY(),float(graph.getX()),float(graph.getRight()));juce::Path path;auto shape=static_cast<magneto::mod::Shape>(juce::jlimit(0,3,modulationPreviewShape));for(int i=0;i<graph.getWidth();i++){float v=magneto::mod::wave(double(i)/juce::jmax(1,graph.getWidth()-1)*2,shape);float x=float(graph.getX()+i),y=graph.getCentreY()-v*graph.getHeight()*.36f;if(i==0)path.startNewSubPath(x,y);else path.lineTo(x,y);}g.setColour(gold);g.strokePath(path,juce::PathStrokeType(1.3f));g.setColour(ivory);g.setFont(12.f);
 for(int i=0;i<2;i++)g.drawFittedText(i==0?tr(u8"Fr\u00e9quence","Frequency"):tr("Profondeur","Depth"),lfoKnobs[size_t(i)].getBounds().withY(lfoKnobs[size_t(i)].getBottom()).withHeight(16),juce::Justification::centred,1);
 for(int i=0;i<8;i++){auto k=lfoMatrix[size_t(i)].getBounds();g.drawFittedText(juce::String::formatted("%02d ",i+1)+cards[size_t(i)].machine.getText(),k.withY(k.getY()-14).withHeight(14),juce::Justification::centred,1);}
 g.drawFittedText(tr(u8"Affectation bipolaire au Drive (\u00b112 dB). Z\u00e9ro : aucune modulation.","Bipolar drive assignment (+/-12 dB). Zero: no modulation."),a.reduced(12).removeFromBottom(30),juce::Justification::centredLeft,2);
}

void MagnetoEditor::initBrowser(){
 browserDirectory=userPresetFile().getSiblingFile("Presets");
 browserPanel.setOpaque(true);addChildComponent(browserPanel);browserList.setModel(this);
 for(auto* c:std::array<juce::Component*,14>{&browserSource,&browserCategory,&browserTag,&browserSearch,&browserName,&browserTags,&browserTitle,&browserCount,&browserStatus,&browserClose,&browserLoad,&browserFavourite,&browserSave,&browserList})browserPanel.addAndMakeVisible(c);
 browserList.setRowHeight(27);browserList.setColour(juce::ListBox::backgroundColourId,juce::Colour(0xff0a131f));browserList.setMultipleSelectionEnabled(false);
 for(auto* b:{&browserSource,&browserCategory,&browserTag})b->onChange=[this]{refreshBrowser();};
 browserSearch.onTextChange=[this]{refreshBrowser();};
 browserClose.onClick=[this]{openBrowser(false);};
 browserLoad.onClick=[this]{loadBrowserSelection();};browserFavourite.onClick=[this]{toggleBrowserFavourite();};
 browserSave.onClick=[this]{if(saveNamedPreset()){browserStatus.setText(tr(u8"Pr\u00e9r\u00e9glage sauvegard\u00e9","Preset saved"),juce::dontSendNotification);browserSource.setSelectedId(3,juce::dontSendNotification);browserCategory.setSelectedId(1,juce::dontSendNotification);browserTag.setSelectedId(1,juce::dontSendNotification);browserSearch.clear();refreshBrowser();}};
 browserTitle.setFont(juce::Font(juce::FontOptions(20.f,juce::Font::bold)));
 for(auto* label:{&browserTitle,&browserCount,&browserStatus})label->setColour(juce::Label::textColourId,ivory);
 browserPanel.setVisible(false);
}
void MagnetoEditor::layoutBrowser(){
 auto zone=rect(magneto::ui::layout(getWidth(),getHeight())[3]);browserPanel.setBounds(zone);
 auto a=browserPanel.getLocalBounds().reduced(12);
 auto top=a.removeFromTop(30);browserClose.setBounds(top.removeFromRight(100).reduced(2));browserTitle.setBounds(top);
 auto filters=a.removeFromTop(33);browserSource.setBounds(filters.removeFromLeft(filters.getWidth()/4).reduced(3));browserCategory.setBounds(filters.removeFromLeft(filters.getWidth()/2).reduced(3));browserTag.setBounds(filters.reduced(3));
 browserSearch.setBounds(a.removeFromTop(32).reduced(3));browserCount.setBounds(a.removeFromTop(23));
 auto bottom=a.removeFromBottom(32);browserStatus.setBounds(bottom);
 auto save=a.removeFromBottom(34);browserSave.setBounds(save.removeFromRight(130).reduced(2));browserTags.setBounds(save.removeFromRight(save.getWidth()/2).reduced(2));browserName.setBounds(save.reduced(2));
 auto actions=a.removeFromBottom(32);browserLoad.setBounds(actions.removeFromLeft(145).reduced(2));browserFavourite.setBounds(actions.removeFromLeft(160).reduced(2));
 browserList.setBounds(a.reduced(2));
}
void MagnetoEditor::openBrowser(bool open){
 browserPanel.setVisible(open);
 if(open){refreshBrowser();layoutBrowser();browserPanel.toFront(false);browserSearch.grabKeyboardFocus();}
}
void MagnetoEditor::translateBrowser(){
 auto setup=[](juce::ComboBox& box,const juce::StringArray& items){int old=juce::jmax(1,box.getSelectedId());box.clear(juce::dontSendNotification);for(int i=0;i<items.size();i++)box.addItem(items[i],i+1);box.setSelectedId(juce::jmin(old,items.size()),juce::dontSendNotification);};
 setup(browserSource,{tr("Tous","All"),tr("Usine","Factory"),tr("Utilisateur","User"),tr("Favoris","Favourites")});
 juce::StringArray cats{tr(u8"Toutes les cat\u00e9gories","All categories")};for(int i=0;i<10;i++)cats.add(tr(categories[i],englishCategories[i]));setup(browserCategory,cats);
 // Tag choices are rebuilt from both factory styles and user metadata in refreshBrowser().
 browserTitle.setText(tr(u8"Navigateur de pr\u00e9r\u00e9glages","Preset browser"),juce::dontSendNotification);
 browserClose.setButtonText(tr("Fermer","Close"));browserLoad.setButtonText(tr("Charger","Load"));browserFavourite.setButtonText(tr("Favori","Favourite"));browserSave.setButtonText(tr("Enregistrer","Save as"));
 browserSearch.setTextToShowWhenEmpty(tr(u8"Rechercher par nom, cat\u00e9gorie ou tag...","Search name, category or tag..."),ivory.withAlpha(.6f));
 browserName.setTextToShowWhenEmpty(tr("Nom du preset utilisateur","User preset name"),ivory.withAlpha(.6f));
 browserTags.setTextToShowWhenEmpty(tr(u8"Tags personnels (s\u00e9par\u00e9s par virgules)","Custom tags (comma separated)"),ivory.withAlpha(.6f));
 refreshBrowser();
}
void MagnetoEditor::refreshBrowser(){
 const int source=browserSource.getSelectedId(),cat=browserCategory.getSelectedId()-2;
 const int previousTag=browserTag.getSelectedId()-2;
 const auto selectedTag=previousTag>=0&&previousTag<browserTagKeys.size()?browserTagKeys[previousTag]:juce::String();
 const auto query=browserSearch.getText().trim();
 auto files=browserDirectory.findChildFiles(juce::File::findFiles,false,"*.xml");
 browserTagKeys.clear();for(auto* style:magneto::presets::styles)browserTagKeys.add(style);
 for(const auto& file:files)if(auto xml=juce::XmlDocument::parse(file))if(xml->hasTagName("MAGNETO_USER_PRESET")){auto tags=juce::StringArray::fromTokens(xml->getStringAttribute("tags"),",","");for(auto& raw:tags){auto key=raw.trim();if(key.isNotEmpty()&&!browserTagKeys.contains(key,true))browserTagKeys.add(key);}}
 browserTag.clear(juce::dontSendNotification);browserTag.addItem(tr("Tous les tags","All tags"),1);
 for(int i=0;i<browserTagKeys.size();i++)browserTag.addItem(i<5?tr(frenchTags[i],magneto::presets::styles[size_t(i)]):browserTagKeys[i],i+2);
 const int tag=browserTagKeys.indexOf(selectedTag,true);browserTag.setSelectedId(tag<0?1:tag+2,juce::dontSendNotification);
 browserEntries.clear();browserList.deselectAllRows();
 auto include=[&](BrowserEntry item,bool user){
  if((source==2&&user)||(source==3&&!user)||(source==4&&!item.fav))return;
  if(cat>=0&&item.category!=cat)return;
  if(tag>=0){auto tags=juce::StringArray::fromTokens(item.tags,",","");bool match=false;for(auto& key:tags)if(key.trim().equalsIgnoreCase(browserTagKeys[tag]))match=true;if(!match)return;}
  auto hay=item.name+" "+item.tags+" "+tr(categories[juce::jlimit(0,9,item.category)],englishCategories[juce::jlimit(0,9,item.category)]);
  auto words=juce::StringArray::fromTokens(query," ","");for(auto& word:words)if(!hay.containsIgnoreCase(word))return;
  browserEntries.push_back(std::move(item));
 };
 for(int i=0;i<magneto::presets::count;i++){
  auto e=magneto::presets::entry(i);int id=i+magneto::presets::first;
  auto style=juce::String(magneto::presets::styles[size_t(e.style)]);
  include({id,e.model/8,juce::String(magneto::rack::names[size_t(e.model)].data())+" - "+tr(frenchTags[e.style],magneto::presets::styles[size_t(e.style)]),style,juce::File(),favourites[size_t(id)]},false);
 }
 if(browserDirectory==userPresetFile().getSiblingFile("Presets")&&userPresetFile().existsAsFile())if(auto old=juce::XmlDocument::parse(userPresetFile()))if(old->hasTagName(processor.parameters.state.getType().toString()))include({5,0,tr(u8"Ancien pr\u00e9r\u00e9glage utilisateur","Legacy user preset"),"Legacy",userPresetFile(),favourites[5]},true);
 for(const auto& file:files){
  auto xml=juce::XmlDocument::parse(file);
  if(!xml||!xml->hasTagName("MAGNETO_USER_PRESET")||!xml->getChildByName(processor.parameters.state.getType().toString()))continue;
  include({0,juce::jlimit(0,9,xml->getIntAttribute("category")),xml->getStringAttribute("name"),xml->getStringAttribute("tags"),file,xml->getBoolAttribute("favourite")},true);
 }
 browserList.updateContent();browserList.repaint();
 browserCount.setText(juce::String(int(browserEntries.size()))+tr(u8" pr\u00e9r\u00e9glages"," presets"),juce::dontSendNotification);selectedRowsChanged(-1);
}
void MagnetoEditor::paintListBoxItem(int row,juce::Graphics& g,int w,int h,bool selected){
 if(row<0||row>=int(browserEntries.size()))return;
 const auto& item=browserEntries[size_t(row)];
 g.fillAll(selected?juce::Colour(0xff604925):(row%2?juce::Colour(0xff182638):juce::Colour(0xff101b2d)));g.setColour(ivory);g.setFont(13.f);
 auto r=juce::Rectangle<int>(0,0,w,h).reduced(6,0);
 g.drawFittedText(item.fav?juce::String::fromUTF8(u8"\u2605"):" ",r.removeFromLeft(24),juce::Justification::centred,1);
 auto info=r.removeFromRight(r.getWidth()*43/100);g.drawFittedText(item.name,r.reduced(2),juce::Justification::centredLeft,1);
 g.setColour(gold);g.drawFittedText(tr(categories[item.category],englishCategories[item.category])+" | "+item.tags,info.reduced(2),juce::Justification::centredLeft,1);
}
void MagnetoEditor::selectedRowsChanged(int){
 int row=browserList.getSelectedRow();bool ok=row>=0&&row<int(browserEntries.size());browserLoad.setEnabled(ok);browserFavourite.setEnabled(ok);
 browserFavourite.setButtonText(ok&&browserEntries[size_t(row)].fav?tr("Retirer favori","Remove favourite"):tr("Ajouter favori","Add favourite"));
}
void MagnetoEditor::loadBrowserSelection(){
 int row=browserList.getSelectedRow();if(row<0||row>=int(browserEntries.size()))return;auto item=browserEntries[size_t(row)];
 if(item.id){checkpoint();loadPreset(item.id);preset.setSelectedId(item.id,juce::dontSendNotification);}
 else{auto xml=juce::XmlDocument::parse(item.file);if(!xml)return;auto* child=xml->getChildByName(processor.parameters.state.getType().toString());if(!child)return;checkpoint();processor.parameters.replaceState(juce::ValueTree::fromXml(*child));preset.setSelectedId(1,juce::dontSendNotification);}
 browserStatus.setText(item.name,juce::dontSendNotification);repaint();
}
void MagnetoEditor::toggleBrowserFavourite(){
 int row=browserList.getSelectedRow();if(row<0||row>=int(browserEntries.size()))return;auto item=browserEntries[size_t(row)];
 if(item.id){favourites[size_t(item.id)]=!item.fav;saveFavourites();refreshPresetList();}
 else{auto xml=juce::XmlDocument::parse(item.file);if(!xml)return;xml->setAttribute("favourite",!item.fav);if(!xml->writeTo(item.file))return;}
 refreshBrowser();for(int i=0;i<int(browserEntries.size());i++)if(item.id?browserEntries[size_t(i)].id==item.id:browserEntries[size_t(i)].file==item.file){browserList.selectRow(i);break;}
}
bool MagnetoEditor::saveNamedPreset(){
 auto name=browserName.getText().trim();if(name.isEmpty()||name.length()>100){browserStatus.setText(tr("Nom requis (100 max)","Name required (100 max)"),juce::dontSendNotification);return false;}
 if(!browserDirectory.createDirectory()){browserStatus.setText(tr("Dossier inaccessible","Folder unavailable"),juce::dontSendNotification);return false;}
 auto file=browserDirectory.getChildFile(juce::Uuid().toString()+".xml");auto state=processor.parameters.copyState().createXml();if(!state)return false;
 juce::XmlElement xml("MAGNETO_USER_PRESET");xml.setAttribute("name",name);xml.setAttribute("tags",browserTags.getText().trim().substring(0,500));
 int cat=browserCategory.getSelectedId()-2;if(cat<0)cat=int(processor.parameters.getRawParameterValue(MagnetoProcessor::slotId(0,"model"))->load())/8;
 xml.setAttribute("category",juce::jlimit(0,9,cat));xml.setAttribute("favourite",false);xml.addChildElement(state.release());
 if(!xml.writeTo(file)){browserStatus.setText(tr("Erreur de sauvegarde","Save failed"),juce::dontSendNotification);return false;}
 return true;
}
void MagnetoEditor::applyLanguage(bool useEnglish,bool persist){
 english=useEnglish;languageChoice.setSelectedId(english?2:1,juce::dontSendNotification);
 languageChoice.setTitle(tr("Langue","Language"));languageChoice.setTooltip(tr("Langue de l'interface","Interface language"));
 auto button=[&](juce::Button& b,const char* fr,const char* en){b.setButtonText(tr(fr,en));};
 auto combo=[&](juce::ComboBox& b,int id,const char* fr,const char* en){b.changeItemText(id,tr(fr,en));};
 const char* enNames[]={"RACK","MACHINES","TAPE LAB","ROUTING","MODULATION","ANALYZERS","PRESET LAB","ADVISOR","HISTORY","SETTINGS"};
 for(int i=0;i<10;i++){tabs[size_t(i)].setTitle(tr(names[i],enNames[i]));tabs[size_t(i)].setTooltip(tr(names[i],enNames[i]));}
 const char* frMaster[]={u8"Entr\u00e9e","Mixage","Largeur","Sortie"};const char* enMaster[]={"Input","Mix","Width","Output"};
 const char* frLab[]={u8"Entr\u00e9e","Drive","Sortie","Mixage"};const char* enLab[]={"Input","Drive","Output","Mix"};
 for(int i=0;i<4;i++){labels[size_t(i)].setText(tr(frMaster[i],enMaster[i]),juce::dontSendNotification);labLabels[size_t(i)].setText(tr(frLab[i],enLab[i]),juce::dontSendNotification);}
 button(protect,u8"PROT\u00c9GER","PROTECT");button(savePreset,"Sauver","Save");button(labActive,"ACTIF","ACTIVE");button(labReplace,"Remplacer","Replace");
 button(settingsAnimations,u8"Animations m\u00e9caniques","Mechanical animations");button(settingsProtection,"Protection de sortie","Output protection");button(settingsMagnetic,u8"DSP magn\u00e9tique exp\u00e9rimental","Experimental magnetic DSP");button(settingsNoise,u8"Souffle magn\u00e9tique","Magnetic hiss");button(settingsWow,"Wow & Flutter (relance audio)","Wow & Flutter (audio restart)");button(settingsPersonality,u8"Profils m\u00e9caniques","Mechanical profiles");
 button(captureA,"Capturer A","Capture A");button(captureB,"Capturer B","Capture B");button(listenA,u8"\u00c9couter A","Listen A");button(listenB,u8"\u00c9couter B","Listen B");button(variation,u8"G\u00e9n\u00e9rer une variation","Generate variation");button(lockMix,u8"Verrouiller le m\u00e9lange","Lock mix");
 button(deltaButton,u8"Signal ajout\u00e9 (Delta)","Added signal (Delta)");button(analyzeButton,"Analyser","Analyze");for(auto& b:applyAdvice)button(b,"Appliquer","Apply");
 button(routeActive,"Alimentation","Power");button(routeEdit,u8"\u00c9diter le module","Edit module");for(auto& c:cards)button(c.edit,u8"\u00c9diter","Edit");
 for(auto* b:{&masterRouting,&routeMode}){combo(*b,1,u8"S\u00e9rie","Series");combo(*b,2,u8"Parall\u00e8le","Parallel");}
 combo(lfoShape,1,"Sinus","Sine");combo(lfoShape,2,"Triangle","Triangle");combo(lfoShape,3,u8"Carr\u00e9","Square");combo(lfoShape,4,"Dent de scie","Sawtooth");
 combo(advisorGoal,1,"Chaleur","Warmth");combo(advisorGoal,2,"Impact","Impact");combo(advisorGoal,3,"Couleur","Colour");
 machineCategories[0].setButtonText(tr("Toutes les machines  80","All machines  80"));for(int i=0;i<10;i++)machineCategories[size_t(i+1)].setButtonText(tr(categories[i],englishCategories[i])+"  08");
 for(auto& b:machineLoad)button(b,"Charger","Load");for(auto& b:machineHistory)button(b,"Histoire","History");
 for(int i=0;i<8;i++)labSlot.changeItemText(i+1,tr("Emplacement ","Slot ")+juce::String::formatted("%02d",i+1));
 machineSearch.setTextToShowWhenEmpty(tr(u8"Rechercher\u2026","Search..."),ivory.withAlpha(.6f));searchPreset.setTooltip(tr(u8"Ouvrir le navigateur de pr\u00e9r\u00e9glages","Open preset browser"));
 if(persist){auto file=userPresetFile().getSiblingFile("Language.txt");if(file.getParentDirectory().createDirectory())file.replaceWithText(english?"en":"fr");}
 translateBrowser();if(getWidth()>0&&getHeight()>0)resized();repaint();
}
