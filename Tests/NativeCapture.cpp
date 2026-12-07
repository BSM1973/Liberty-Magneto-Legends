#include "PluginProcessor.h"
#include "PluginEditor.h"
#include "UI/Geometry.h"
#include "UI/Faceplate.h"
#include "Rack/Rack.h"
#include <iostream>
int main(int argc,char** argv){
 juce::ScopedJuceInitialiser_GUI gui;
 if(argc!=2)return 2;
 juce::File dir(juce::String::fromUTF8(argv[1]));if(dir.createDirectory().failed())return 3;
 MagnetoProcessor processor;processor.prepareToPlay(48000,256);
 std::unique_ptr<juce::AudioProcessorEditor> editor(processor.createEditor());
 for(auto size:{std::pair<int,int>{1568,986},{1870,1176},{1280,800},{960,600}}){
  editor->setSize(size.first,size.second);
  editor->setVisible(true);
  auto image=editor->createComponentSnapshot(editor->getLocalBounds(),true,1.f);
  auto file=dir.getChildFile("rack-"+juce::String(size.first)+"x"+juce::String(size.second)+".png");
  file.deleteFile();juce::FileOutputStream stream(file);juce::PNGImageFormat png;
  if(!stream.openedOk()||!image.isValid()||!png.writeImageToStream(image,stream))return 4;
  stream.flush();std::cout<<file.getFileName()<<std::endl;
 }

 // All eight machines enabled, host transport played and stopped in a controlled message-thread test.
 auto& native=static_cast<MagnetoEditor&>(*editor);
 auto set=[&](juce::String id,float value){if(auto* p=processor.parameters.getParameter(id))p->setValueNotifyingHost(p->convertTo0to1(value));};
 set("host_sync",1);
 for(int i=0;i<8;i++)set(MagnetoProcessor::slotId(i,"active"),1);
 editor->setSize(1568,986);
 // Synchronise attachments before recording the first frame.
 // APVTS attachments update synchronously on the message thread.
 processor.hostState.store(magneto::transport::HostState::stopped);
 auto first=editor->createComponentSnapshot(editor->getLocalBounds(),true,1.f);
 processor.hostState.store(magneto::transport::HostState::playing);
 for(int i=0;i<60;i++)native.advanceVisualTransport(1.0/60);
 auto second=editor->createComponentSnapshot(editor->getLocalBounds(),true,1.f);
 auto zones=magneto::ui::layout(1568,986);
 for(int i=0;i<8;i++){
   auto q=magneto::ui::slot(zones[3],i);int changes=0;
   // Compare interior faceplate only; ignore power text and VU controls.
   for(int y=q.y+q.h*20/100;y<q.y+q.h*62/100;y+=2)for(int x=q.x+q.w*8/100;x<q.x+q.w*92/100;x+=2)if(first.getPixelAt(x,y)!=second.getPixelAt(x,y))++changes;
   std::cout<<"Slot "<<i+1<<" changed samples "<<changes<<std::endl;if(changes<10)return 5;
 }
 processor.hostState.store(magneto::transport::HostState::stopped);
 for(int i=0;i<600;i++)native.advanceVisualTransport(1.0/60);
 auto stopped=editor->createComponentSnapshot(editor->getLocalBounds(),true,1.f);
 for(int i=0;i<30;i++)native.advanceVisualTransport(1.0/60);
 auto after=editor->createComponentSnapshot(editor->getLocalBounds(),true,1.f);
 for(int i=0;i<8;i++){auto q=magneto::ui::slot(zones[3],i);for(int y=q.y+q.h*20/100;y<q.y+q.h*62/100;y+=3)for(int x=q.x+q.w*8/100;x<q.x+q.w*92/100;x+=3)if(stopped.getPixelAt(x,y)!=after.getPixelAt(x,y))return 6;}
 juce::PNGImageFormat png;
 for(auto entry:{std::pair<const char*,juce::Image>{"eight-before.png",first},{"eight-playing.png",second},{"eight-stopped.png",stopped}}){auto file=dir.getChildFile(entry.first);file.deleteFile();juce::FileOutputStream stream(file);if(!stream.openedOk()||!png.writeImageToStream(entry.second,stream))return 7;stream.flush();}

 // Render all 80 actual faceplate components, grouped by the ten catalog categories.
 for(int category=0;category<10;category++){
  juce::Image sheet(juce::Image::RGB,1440,480,true);
  juce::Graphics g(sheet);g.fillAll(juce::Colour(0xff101b2d));
  for(int j=0;j<8;j++){
    int id=category*8+j,x=(j%4)*360,y=(j/4)*240;
    magneto::transport::Reels reels;reels.seek(.25);
    magneto::ui::faceplate(g,juce::Rectangle<float>(float(x+8),float(y+28),344.f,202.f),reels.frame(),id);
    g.setColour(juce::Colour(0xffe6ce9e));g.setFont(15.f);g.drawFittedText(juce::String::formatted("%02d  ",id+1)+juce::String(magneto::rack::names[size_t(id)].data()),x+8,y+5,344,22,juce::Justification::centredLeft,1);
  }
  auto file=dir.getChildFile("catalog-"+juce::String::formatted("%02d",category+1)+".png");file.deleteFile();juce::FileOutputStream stream(file);if(!stream.openedOk()||!png.writeImageToStream(sheet,stream))return 8;stream.flush();
 }
 return 0;
}
