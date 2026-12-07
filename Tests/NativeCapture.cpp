#include "PluginProcessor.h"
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
 return 0;
}
