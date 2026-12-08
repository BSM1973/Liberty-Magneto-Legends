#include "PluginProcessor.h"
#include "PluginEditor.h"
#include "GainMath.h"
#include "Rack/Stage.h"
#include "Rack/Master.h"
MagnetoProcessor::MagnetoProcessor()
    : AudioProcessor(BusesProperties().withInput("Input", juce::AudioChannelSet::stereo(), true).withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      parameters(*this, nullptr, "MAGNETO_STATE", layout()) {
    input = parameters.getRawParameterValue("input");
    output = parameters.getRawParameterValue("output");
    mix = parameters.getRawParameterValue("mix");
    width = parameters.getRawParameterValue("width");masterActive=parameters.getRawParameterValue("master_active");routing=parameters.getRawParameterValue("master_routing");protection=parameters.getRawParameterValue("master_protect");routeBalance=parameters.getRawParameterValue("route_balance");routeDirect=parameters.getRawParameterValue("route_direct");
    for(int i=0;i<8;i++){auto& s=slotDSP[size_t(i)];s.in=parameters.getRawParameterValue(slotId(i,"input"));s.drive=parameters.getRawParameterValue(slotId(i,"drive"));s.out=parameters.getRawParameterValue(slotId(i,"output"));s.wet=parameters.getRawParameterValue(slotId(i,"mix"));s.enabled=parameters.getRawParameterValue(slotId(i,"active"));s.model=parameters.getRawParameterValue(slotId(i,"model"));}
}
juce::AudioProcessorValueTreeState::ParameterLayout MagnetoProcessor::layout() {
    juce::AudioProcessorValueTreeState::ParameterLayout p;
    p.add(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID{"input",1}, "Input", juce::NormalisableRange<float>{-24.f,24.f,0.1f},0.f));
    p.add(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID{"output",1}, "Output", juce::NormalisableRange<float>{-24.f,24.f,0.1f},0.f));
    p.add(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID{"mix",1}, "Mix", juce::NormalisableRange<float>{0.f,100.f,0.1f},100.f));
    p.add(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID{"width",1}, "Width", juce::NormalisableRange<float>{0.f,200.f,0.1f},100.f));
    const int defaults[]={0,9,21,28,36,48,56,67};
    const int defaultSpeed[]={5,5,4,3,3,1,3,3};
    for(int i=0;i<8;i++){
      auto add=[&](const char* key,float lo,float hi,float def){auto id=slotId(i,key);p.add(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID{id,1},id,juce::NormalisableRange<float>{lo,hi,.1f},def));};
      add("input",-24,24,0);add("drive",0,24,0);add("output",-24,24,0);add("mix",0,100,100);
      p.add(std::make_unique<juce::AudioParameterBool>(juce::ParameterID{slotId(i,"active"),1},slotId(i,"active"),i==0));
      p.add(std::make_unique<juce::AudioParameterInt>(juce::ParameterID{slotId(i,"model"),1},slotId(i,"model"),0,79,defaults[i]));
      p.add(std::make_unique<juce::AudioParameterInt>(juce::ParameterID{slotId(i,"speed"),1},slotId(i,"speed"),0,6,defaultSpeed[i]));
    }
    p.add(std::make_unique<juce::AudioParameterBool>(juce::ParameterID{"host_sync",1},"Host Sync",false));
    p.add(std::make_unique<juce::AudioParameterBool>(juce::ParameterID{"master_active",1},"Master Active",true));
    p.add(std::make_unique<juce::AudioParameterInt>(juce::ParameterID{"master_routing",1},"Master Routing",0,1,0));
    p.add(std::make_unique<juce::AudioParameterBool>(juce::ParameterID{"master_protect",1},"Sample Peak Protection",false));
    p.add(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID{"route_balance",1},"Parallel balance",juce::NormalisableRange<float>{-100,100,.1f},0));
    p.add(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID{"route_direct",1},"Rack direct",juce::NormalisableRange<float>{0,100,.1f},0));
    return p;
}
bool MagnetoProcessor::isBusesLayoutSupported(const BusesLayout& b) const {
    const auto out = b.getMainOutputChannelSet();
    return (out == juce::AudioChannelSet::mono() || out == juce::AudioChannelSet::stereo()) && out == b.getMainInputChannelSet();
}
void MagnetoProcessor::prepareToPlay(double rate, int) {
    inputGain.reset(rate, 0.02); outputGain.reset(rate, 0.02); blend.reset(rate, 0.02); stereoWidth.reset(rate,0.02);activeFade.reset(rate,.02);routingFade.reset(rate,.02);balanceFade.reset(rate,.02);directFade.reset(rate,.02);balanceFade.setCurrentAndTargetValue(routeBalance->load()*.01f);directFade.setCurrentAndTargetValue(routeDirect->load()*.01f);protectionFade.reset(rate,.02);routingFade.setCurrentAndTargetValue(routing->load());protectionFade.setCurrentAndTargetValue(protection->load());activeFade.setCurrentAndTargetValue(masterActive->load());
    inputGain.setCurrentAndTargetValue(magneto::dbToLinear(input->load()));
    outputGain.setCurrentAndTargetValue(magneto::dbToLinear(output->load()));
    blend.setCurrentAndTargetValue(mix->load()*0.01f); stereoWidth.setCurrentAndTargetValue(width->load()*.01f);
    for(int c=0;c<2;++c){inputMeter[c].store(0);outputMeter[c].store(0);}
    for(int i=0;i<8;i++){auto&s=slotDSP[size_t(i)];for(auto* p:{&s.a,&s.b,&s.c,&s.d,&s.e})p->reset(rate,.02);s.a.setCurrentAndTargetValue(magneto::dbToLinear(s.in->load()));s.b.setCurrentAndTargetValue(s.drive->load());s.c.setCurrentAndTargetValue(magneto::dbToLinear(s.out->load()));s.d.setCurrentAndTargetValue(s.wet->load()*.01f);s.e.setCurrentAndTargetValue(s.enabled->load());slotLevels[i][0].store(0);slotLevels[i][1].store(0);}
}
void MagnetoProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&) {
    juce::ScopedNoDenormals noDenormals;
    using HS=magneto::transport::HostState;
    auto host=HS::unavailable;
    if(auto* playhead=getPlayHead())if(auto pos=playhead->getPosition())host=pos->getIsRecording()?HS::recording:pos->getIsPlaying()?HS::playing:HS::stopped;
    hostState.store(host,std::memory_order_relaxed);
    for (int c=getTotalNumInputChannels(); c<buffer.getNumChannels(); ++c) buffer.clear(c,0,buffer.getNumSamples());
    inputGain.setTargetValue(magneto::dbToLinear(input->load()));
    outputGain.setTargetValue(magneto::dbToLinear(output->load()));
    blend.setTargetValue(mix->load()*0.01f);
    const int channels = juce::jmin(buffer.getNumChannels(), getTotalNumInputChannels());
    double sumIn[2]{}, sumOut[2]{};
    stereoWidth.setTargetValue(width->load()*.01f);activeFade.setTargetValue(masterActive->load());routingFade.setTargetValue(routing->load());balanceFade.setTargetValue(routeBalance->load()*.01f);directFade.setTargetValue(routeDirect->load()*.01f);protectionFade.setTargetValue(protection->load());
    double slotSum[8][2]{};
    for(auto&s:slotDSP){s.a.setTargetValue(magneto::dbToLinear(s.in->load()));s.b.setTargetValue(s.drive->load());s.c.setTargetValue(magneto::dbToLinear(s.out->load()));s.d.setTargetValue(s.wet->load()*.01f);s.e.setTargetValue(s.enabled->load());}
    auto data = buffer.getArrayOfWritePointers();
    for (int i=0; i<buffer.getNumSamples(); ++i) {
        const float in = inputGain.getNextValue(), out = outputGain.getNextValue(), m = blend.getNextValue();
        float drySample[2]{};
        for (int c=0; c<channels; ++c) {
            const float dry=data[c][i];drySample[c]=dry;
            sumIn[c]+=double(dry)*dry;
            data[c][i]=dry*in;
        }
        const float route=routingFade.getNextValue(),bal=balanceFade.getNextValue(),direct=directFade.getNextValue();
        float branchA[2]{},branchB[2]{};
        for(int ch=0;ch<channels;ch++)branchB[ch]=data[ch][i];
        for(int j=0;j<8;j++){auto&s=slotDSP[size_t(j)];float a=s.a.getNextValue(),b=s.b.getNextValue(),c=s.c.getNextValue(),d=s.d.getNextValue(),e=s.e.getNextValue();
          for(int ch=0;ch<channels;ch++){
            float x=data[ch][i], y=magneto::rack::processStage(x,a,b,c,d,e);
            float measuredIn=x,measuredOut=y;
            if(j>=4){float px=branchB[ch],py=magneto::rack::processStage(px,a,b,c,d,e);branchB[ch]=py;measuredIn=magneto::mix(x,px,route);measuredOut=magneto::mix(y,py,route);}
            data[ch][i]=y;slotSum[j][0]+=double(measuredIn)*measuredIn;slotSum[j][1]+=double(measuredOut)*measuredOut;
            if(j==3)branchA[ch]=y;
          }
        }
        for(int ch=0;ch<channels;ch++)data[ch][i]=magneto::rack::advancedRoute(data[ch][i],branchA[ch],branchB[ch],drySample[ch]*in,route,bal,direct);
        // Global mix references the input signal before the rack.
        // Input gain is part of the processed path.
        for(int ch=0;ch<channels;ch++)data[ch][i]=magneto::mix(drySample[ch],data[ch][i],m)*out;
        const float w=stereoWidth.getNextValue();
        if(channels==2){float mid=(data[0][i]+data[1][i])*.5f, side=(data[0][i]-data[1][i])*.5f*w;data[0][i]=mid+side;data[1][i]=mid-side;}
        float activeNow=activeFade.getNextValue(),protectNow=protectionFade.getNextValue();for(int c=0;c<channels;++c){data[c][i]=magneto::rack::sampleProtect(data[c][i],protectNow);data[c][i]=magneto::mix(drySample[c],data[c][i],activeNow);sumOut[c]+=double(data[c][i])*data[c][i];}
    }
    const int n=juce::jmax(1,buffer.getNumSamples());
    for(int j=0;j<8;j++)for(int k=0;k<2;k++)slotLevels[j][k].store(float(std::sqrt(slotSum[j][k]/(double(n)*juce::jmax(1,channels)))),std::memory_order_relaxed);
    for(int c=0;c<2;++c){inputMeter[c].store(float(std::sqrt(sumIn[c]/n)),std::memory_order_relaxed);outputMeter[c].store(float(std::sqrt(sumOut[c]/n)),std::memory_order_relaxed);}
}
void MagnetoProcessor::getStateInformation(juce::MemoryBlock& dest) {
    if (auto xml=parameters.copyState().createXml()) copyXmlToBinary(*xml,dest);
}
void MagnetoProcessor::setStateInformation(const void* data,int size) {
    if (auto xml=getXmlFromBinary(data,size))
        if (xml->hasTagName(parameters.state.getType().toString()))
            parameters.replaceState(juce::ValueTree::fromXml(*xml));
}
juce::AudioProcessorEditor* MagnetoProcessor::createEditor() { return new MagnetoEditor(*this); }
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new MagnetoProcessor(); }
