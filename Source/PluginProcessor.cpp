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
    width = parameters.getRawParameterValue("width");masterActive=parameters.getRawParameterValue("master_active");routing=parameters.getRawParameterValue("master_routing");protection=parameters.getRawParameterValue("master_protect");deltaParam=parameters.getRawParameterValue("monitor_delta");routeBalance=parameters.getRawParameterValue("route_balance");routeDirect=parameters.getRawParameterValue("route_direct");
    experimentalParam=parameters.getRawParameterValue("experimental_magnetic");magneticNoiseParam=parameters.getRawParameterValue("magnetic_noise");wowModeParam=parameters.getRawParameterValue("wow_mode");wowDepthParam=parameters.getRawParameterValue("wow_depth");mechanicalParam=parameters.getRawParameterValue("mechanical_personality");oversamplingParam=parameters.getRawParameterValue("magnetic_oversampling");modRate=parameters.getRawParameterValue("mod_rate");modDepth=parameters.getRawParameterValue("mod_depth");modShape=parameters.getRawParameterValue("mod_shape");
    for(int i=0;i<8;i++)modRoutes[size_t(i)]=parameters.getRawParameterValue(slotId(i,"mod_drive"));
    for(int i=0;i<8;i++){auto& s=slotDSP[size_t(i)];s.in=parameters.getRawParameterValue(slotId(i,"input"));s.drive=parameters.getRawParameterValue(slotId(i,"drive"));s.out=parameters.getRawParameterValue(slotId(i,"output"));s.wet=parameters.getRawParameterValue(slotId(i,"mix"));s.enabled=parameters.getRawParameterValue(slotId(i,"active"));s.model=parameters.getRawParameterValue(slotId(i,"model"));s.speed=parameters.getRawParameterValue(slotId(i,"speed"));}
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
    p.add(std::make_unique<juce::AudioParameterBool>(juce::ParameterID{"monitor_delta",1},"Delta monitoring",false));
    p.add(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID{"route_balance",1},"Parallel balance",juce::NormalisableRange<float>{-100,100,.1f},0));
    p.add(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID{"route_direct",1},"Rack direct",juce::NormalisableRange<float>{0,100,.1f},0));
    p.add(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID{"mod_rate",1},"LFO rate",juce::NormalisableRange<float>{.01f,20.f,.01f,.4f},.5f));
    p.add(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID{"mod_depth",1},"LFO depth",juce::NormalisableRange<float>{0,100,.1f},0));
    p.add(std::make_unique<juce::AudioParameterChoice>(juce::ParameterID{"mod_shape",1},"LFO shape",juce::StringArray{"Sine","Triangle","Square","Saw"},0));
    for(int i=0;i<8;i++)p.add(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID{slotId(i,"mod_drive"),1},slotId(i,"mod_drive"),juce::NormalisableRange<float>{-100,100,.1f},0));
    p.add(std::make_unique<juce::AudioParameterBool>(juce::ParameterID{"visual_animations",1},"Visual animations",true));
    p.add(std::make_unique<juce::AudioParameterBool>(juce::ParameterID{"experimental_magnetic",1},"Experimental magnetic 1x",false));
    p.add(std::make_unique<juce::AudioParameterBool>(juce::ParameterID{"magnetic_noise",1},"Magnetic profile hiss",false));
    p.add(std::make_unique<juce::AudioParameterBool>(juce::ParameterID{"wow_mode",1},"Wow and flutter (audio restart required)",false,juce::AudioParameterBoolAttributes().withAutomatable(false)));
    p.add(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID{"wow_depth",1},"Wow and flutter depth",juce::NormalisableRange<float>{0,100,.1f},50));
    p.add(std::make_unique<juce::AudioParameterChoice>(juce::ParameterID{"magnetic_oversampling",1},"Magnetic oversampling (audio restart required)",juce::StringArray{"1x","2x","4x","8x","16x"},0,juce::AudioParameterChoiceAttributes().withAutomatable(false)));
    p.add(std::make_unique<juce::AudioParameterBool>(juce::ParameterID{"mechanical_personality",1},"Mechanical machine profiles",false));
    return p;
}
bool MagnetoProcessor::isBusesLayoutSupported(const BusesLayout& b) const {
    const auto out = b.getMainOutputChannelSet();
    return (out == juce::AudioChannelSet::mono() || out == juce::AudioChannelSet::stereo()) && out == b.getMainInputChannelSet();
}
void MagnetoProcessor::prepareExperimentalSlot(int slot,int model) noexcept {
    experimentalModels[size_t(slot)]=model;
    for(unsigned path=0;path<2;path++)for(unsigned ch=0;ch<2;ch++)experimentalStages[size_t(slot)][path][ch].prepare(experimentalRate,model,123u+unsigned(slot)*104729u+path*1543u+ch*7919u);
}
magneto::magnetic::MechanicalProfile MagnetoProcessor::mechanicalTarget() const noexcept {
    using namespace magneto::magnetic;
    if(mechanicalParam->load()<.5f)return standardTransport;
    MechanicalAccumulator accumulator;
    for(const auto& slot:slotDSP)accumulator.add(mechanicalProfile(int(slot.model->load()),int(slot.speed->load())),double(slot.enabled->load())*slot.wet->load()*.01);
    return accumulator.result();
}
void MagnetoProcessor::updateMechanicalTarget(bool immediate) noexcept {
    const auto p=mechanicalTarget();const double values[]{p.wowMs,p.flutterMs,p.wowHz,p.flutterHz};
    for(size_t i=0;i<4;i++){if(immediate)mechanicalSmooth[i].setCurrentAndTargetValue(values[i]);else mechanicalSmooth[i].setTargetValue(values[i]);}
}
void MagnetoProcessor::prepareToPlay(double rate, int) {
    // The latency mode is latched outside the audio callback; depth is automatable.
    wowPrepared=wowModeParam->load()>.5f;
    if(wowPrepared){wowWet.prepare(rate,.35,.08,1,true);wowDry.prepare(rate,0,0,0);}
    oversamplingFactor=1<<juce::jlimit(0,4,int(oversamplingParam->load()));
    const unsigned slotLatency=oversamplingFactor==1?0u:48u;
    const double preparedRate=std::clamp(std::isfinite(rate)?rate:48000.,8000.,384000.);
    for(int id=0;id<80;id++)preparedStageBank[size_t(id)].prepare(preparedRate,id);
    for(auto& slot:experimentalStages)for(auto& path:slot)for(auto& channel:path){channel.configureOversampling(oversamplingFactor);channel.setPreparedBank(&preparedStageBank);}
    for(auto& slot:legacyDelays)for(auto& path:slot)for(auto& channel:path)channel.prepare(slotLatency);
    for(int ch=0;ch<2;ch++){parallelAlignA[size_t(ch)].prepare(4*slotLatency);parallelAlignB[size_t(ch)].prepare(4*slotLatency);rackDryDelay[size_t(ch)].prepare(8*slotLatency);rackDirectDelay[size_t(ch)].prepare(8*slotLatency);}
    setLatencySamples(int(8*slotLatency)+(wowPrepared?wowWet.latency():0));
    for(auto& s:mechanicalSmooth)s.reset(rate,.05);updateMechanicalTarget(true);
    wowDepthFade.reset(rate,.02);wowDepthFade.setCurrentAndTargetValue(wowDepthParam->load()*.01f);
    experimentalRate=rate;magneticNoiseFade.reset(rate,.02);magneticNoiseFade.setCurrentAndTargetValue(magneticNoiseParam->load());experimentalFade.reset(rate,.02);experimentalFade.setCurrentAndTargetValue(experimentalParam->load());
    for(int j=0;j<8;j++)prepareExperimentalSlot(j,juce::jlimit(0,79,int(slotDSP[size_t(j)].model->load())));
    // High-rate oversampled crossfades are admitted in bounded groups.
    const unsigned transitionLimit=oversamplingFactor==1?8u:(rate>=192000.||oversamplingFactor>=8?1u:(rate>=96000.||oversamplingFactor>=4?2u:8u));
    transitionBudget.reset(experimentalModels,experimentalStages[0][0][0].transitionSamples(),transitionLimit);
    spectrumCapture.reset();deltaFade.reset(rate,.02);deltaFade.setCurrentAndTargetValue(deltaParam->load());
    lfo.reset(rate);modRateSmooth.reset(rate,.02);modDepthSmooth.reset(rate,.02);modWaveSmooth.reset(rate,.001);modRateSmooth.setCurrentAndTargetValue(modRate->load());modDepthSmooth.setCurrentAndTargetValue(modDepth->load()*.01f);modWaveSmooth.setCurrentAndTargetValue(0);
    for(int i=0;i<8;i++){auto& sm=modRouteSmooth[size_t(i)];sm.reset(rate,.02);sm.setCurrentAndTargetValue(modRoutes[size_t(i)]->load()*.01f);}
    inputGain.reset(rate, 0.02); outputGain.reset(rate, 0.02); blend.reset(rate, 0.02); stereoWidth.reset(rate,0.02);activeFade.reset(rate,.02);routingFade.reset(rate,.02);balanceFade.reset(rate,.02);directFade.reset(rate,.02);balanceFade.setCurrentAndTargetValue(routeBalance->load()*.01f);directFade.setCurrentAndTargetValue(routeDirect->load()*.01f);protectionFade.reset(rate,.02);routingFade.setCurrentAndTargetValue(routing->load());protectionFade.setCurrentAndTargetValue(protection->load());activeFade.setCurrentAndTargetValue(masterActive->load());
    inputGain.setCurrentAndTargetValue(magneto::dbToLinear(input->load()));
    outputGain.setCurrentAndTargetValue(magneto::dbToLinear(output->load()));
    blend.setCurrentAndTargetValue(mix->load()*0.01f); stereoWidth.setCurrentAndTargetValue(width->load()*.01f);
    for(int c=0;c<2;++c){inputMeter[c].store(0);outputMeter[c].store(0);outputPeak[c].store(0);}crestDb.store(0);correlation.store(0);
    for(int i=0;i<8;i++){auto&s=slotDSP[size_t(i)];for(auto* p:{&s.a,&s.b,&s.c,&s.d,&s.e})p->reset(rate,.02);s.a.setCurrentAndTargetValue(magneto::dbToLinear(s.in->load()));s.b.setCurrentAndTargetValue(s.drive->load());s.c.setCurrentAndTargetValue(magneto::dbToLinear(s.out->load()));s.d.setCurrentAndTargetValue(s.wet->load()*.01f);s.e.setCurrentAndTargetValue(s.enabled->load());slotLevels[i][0].store(0);slotLevels[i][1].store(0);}
}
void MagnetoProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&) {processInternal(buffer,false);}
void MagnetoProcessor::processInternal(juce::AudioBuffer<float>& buffer,bool hostBypass) {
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
    double sumIn[2]{}, sumOut[2]{},cross=0;float peaks[2]{},inPeak=0;
    stereoWidth.setTargetValue(width->load()*.01f);activeFade.setTargetValue(masterActive->load());routingFade.setTargetValue(routing->load());balanceFade.setTargetValue(routeBalance->load()*.01f);directFade.setTargetValue(routeDirect->load()*.01f);protectionFade.setTargetValue(protection->load());
    deltaFade.setTargetValue(deltaParam->load());wowDepthFade.setTargetValue(wowDepthParam->load()*.01f);if(wowPrepared)updateMechanicalTarget(false);
    modRateSmooth.setTargetValue(modRate->load());modDepthSmooth.setTargetValue(modDepth->load()*.01f);
    auto shape=static_cast<magneto::mod::Shape>(juce::jlimit(0,3,int(modShape->load())));
    for(int i=0;i<8;i++)modRouteSmooth[size_t(i)].setTargetValue(modRoutes[size_t(i)]->load()*.01f);
    float magneticTarget=experimentalParam->load();
    bool starting=magneticTarget>.5f&&experimentalFade.getCurrentValue()==0;
    experimentalFade.setTargetValue(magneticTarget);magneticNoiseFade.setTargetValue(magneticNoiseParam->load());
    if(oversamplingFactor>1||magneticTarget>.5f||experimentalFade.getCurrentValue()>0)for(int j=0;j<8;j++){int model=juce::jlimit(0,79,int(slotDSP[size_t(j)].model->load()));if(oversamplingFactor>1)transitionBudget.request(unsigned(j),model);else if(starting)prepareExperimentalSlot(j,model);else if(experimentalModels[size_t(j)]!=model){experimentalModels[size_t(j)]=model;for(auto& path:experimentalStages[size_t(j)])for(auto& channel:path)channel.request(model);}}
    double slotSum[8][2]{};
    for(auto&s:slotDSP){s.a.setTargetValue(magneto::dbToLinear(s.in->load()));s.b.setTargetValue(s.drive->load());s.c.setTargetValue(magneto::dbToLinear(s.out->load()));s.d.setTargetValue(s.wet->load()*.01f);s.e.setTargetValue(s.enabled->load());}
    auto data = buffer.getArrayOfWritePointers();
    for (int i=0; i<buffer.getNumSamples(); ++i) {
        if(oversamplingFactor>1&&channels>0){const unsigned admitted=transitionBudget.tick();if(admitted)for(unsigned j=0;j<8;j++)if(admitted&(1u<<j)){const int model=transitionBudget.model(j);experimentalModels[j]=model;for(auto& path:experimentalStages[j])for(auto& channel:path)channel.request(model);}}
        const float in = inputGain.getNextValue(), out = outputGain.getNextValue(), m = blend.getNextValue();
        float drySample[2]{};
        for (int c=0; c<channels; ++c) {
            const float dry=data[c][i];drySample[c]=dry;
            sumIn[c]+=double(dry)*dry;inPeak=std::max(inPeak,std::abs(dry));
            data[c][i]=dry*in;
        }
        const float depth=modDepthSmooth.getNextValue();
        const float wave=lfo.next(modRateSmooth.getNextValue(),shape);
        // A one-pole transition softens discontinuities without changing phase.
        modWaveSmooth.setTargetValue(wave);const float smoothWave=modWaveSmooth.getNextValue();
        const float route=routingFade.getNextValue(),bal=balanceFade.getNextValue(),direct=directFade.getNextValue(),magneticNow=experimentalFade.getNextValue(),noiseNow=magneticNoiseFade.getNextValue();

        float branchA[2]{},branchB[2]{};
        for(int ch=0;ch<channels;ch++)branchB[ch]=data[ch][i];
        for(int j=0;j<8;j++){auto&s=slotDSP[size_t(j)];float a=s.a.getNextValue(),b=magneto::mod::drive(s.b.getNextValue(),depth,modRouteSmooth[size_t(j)].getNextValue(),smoothWave),c=s.c.getNextValue(),d=s.d.getNextValue(),e=s.e.getNextValue();
          for(int ch=0;ch<channels;ch++){
            float x=data[ch][i], y=legacyDelays[size_t(j)][0][size_t(ch)].process(magneto::rack::processStage(x,a,b,c,d,e));if(oversamplingFactor>1||magneticNow>0){float mag=experimentalStages[size_t(j)][0][size_t(ch)].process(x,a,b,c,d,e,noiseNow);if(magneticNow>0)y=magneto::mix(y,mag,magneticNow);}
            float measuredIn=x,measuredOut=y;
            if(j>=4){float px=branchB[ch],py=legacyDelays[size_t(j)][1][size_t(ch)].process(magneto::rack::processStage(px,a,b,c,d,e));if(oversamplingFactor>1||magneticNow>0){float mag=experimentalStages[size_t(j)][1][size_t(ch)].process(px,a,b,c,d,e,noiseNow);if(magneticNow>0)py=magneto::mix(py,mag,magneticNow);}branchB[ch]=py;measuredIn=magneto::mix(x,px,route);measuredOut=magneto::mix(y,py,route);}
            data[ch][i]=y;slotSum[j][0]+=double(measuredIn)*measuredIn;slotSum[j][1]+=double(measuredOut)*measuredOut;
            if(j==3)branchA[ch]=y;
          }
        }
        for(int ch=0;ch<channels;ch++){
            const float directSignal=rackDirectDelay[size_t(ch)].process(drySample[ch]*in);
            drySample[ch]=rackDryDelay[size_t(ch)].process(drySample[ch]);
            data[ch][i]=magneto::rack::advancedRoute(data[ch][i],parallelAlignA[size_t(ch)].process(branchA[ch]),parallelAlignB[size_t(ch)].process(branchB[ch]),directSignal,route,bal,direct);
        }
        // Global transport stage: keep dry, delta and master bypass at the same nominal latency.
        const float wowDepth=wowDepthFade.getNextValue();
        if(wowPrepared&&channels>0){
            auto dry=wowDry.process(drySample[0],channels==2?drySample[1]:0.f);
            magneto::magnetic::MechanicalProfile transport{mechanicalSmooth[0].getNextValue(),mechanicalSmooth[1].getNextValue(),mechanicalSmooth[2].getNextValue(),mechanicalSmooth[3].getNextValue()};
            auto wet=wowWet.processProfile(data[0][i],channels==2?data[1][i]:0.f,wowDepth,transport);
            for(int ch=0;ch<channels;ch++){drySample[ch]=dry[size_t(ch)];data[ch][i]=wet[size_t(ch)];}
        }
        // Global mix references the input signal before the rack.
        // Input gain is part of the processed path.
        for(int ch=0;ch<channels;ch++)data[ch][i]=magneto::mix(drySample[ch],data[ch][i],m)*out;
        const float w=stereoWidth.getNextValue();
        if(channels==2){float mid=(data[0][i]+data[1][i])*.5f, side=(data[0][i]-data[1][i])*.5f*w;data[0][i]=mid+side;data[1][i]=mid-side;}
        float activeNow=activeFade.getNextValue(),protectNow=protectionFade.getNextValue(),deltaNow=deltaFade.getNextValue();for(int c=0;c<channels;++c){data[c][i]=magneto::rack::sampleProtect(data[c][i],protectNow);data[c][i]=magneto::mix(drySample[c],magneto::analysis::delta(data[c][i],drySample[c],deltaNow),activeNow);if(hostBypass)data[c][i]=drySample[c];sumOut[c]+=double(data[c][i])*data[c][i];peaks[c]=std::max(peaks[c],std::abs(data[c][i]));}if(channels==2)cross+=double(data[0][i])*data[1][i];if(channels>0)spectrumCapture.push(channels==2?.5f*(data[0][i]+data[1][i]):data[0][i]);
    }
    const int n=juce::jmax(1,buffer.getNumSamples());
    if(buffer.getNumSamples()>0){
      const double rms=std::sqrt((sumIn[0]+sumIn[1])/(double(n)*juce::jmax(1,channels)));
      crestDb.store(rms>1.e-12?float(20*std::log10(std::max(1.,double(inPeak)/rms))):0.f,std::memory_order_relaxed);
      const double den=std::sqrt(sumOut[0]*sumOut[1]);
      correlation.store(channels==2&&den>1.e-20?float(juce::jlimit(-1.,1.,cross/den)):0.f,std::memory_order_relaxed);
      for(int ch=0;ch<2;ch++)outputPeak[ch].store(peaks[ch],std::memory_order_relaxed);
    }
    for(int j=0;j<8;j++)for(int k=0;k<2;k++)slotLevels[j][k].store(float(std::sqrt(slotSum[j][k]/(double(n)*juce::jmax(1,channels)))),std::memory_order_relaxed);
    for(int c=0;c<2;++c){inputMeter[c].store(float(std::sqrt(sumIn[c]/n)),std::memory_order_relaxed);outputMeter[c].store(float(std::sqrt(sumOut[c]/n)),std::memory_order_relaxed);}
}
void MagnetoProcessor::processBlockBypassed(juce::AudioBuffer<float>& buffer,juce::MidiBuffer&) {
    // Keep the rack, smoothing and both delay histories warm; emit only aligned dry.
    processInternal(buffer,true);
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
