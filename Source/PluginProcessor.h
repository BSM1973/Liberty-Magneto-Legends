#pragma once
#include <JuceHeader.h>
#include <array>
#include "Transport/HostSync.h"
#include "Analysis/Spectrum.h"
#include "Modulation/LFO.h"
#include "Magnetic/ModelTransition.h"
#include "Magnetic/TransitionBudget.h"
#include "Magnetic/AlignedWowFlutter.h"
class MagnetoProcessor final : public juce::AudioProcessor {
public:
    MagnetoProcessor();
    void prepareToPlay(double, int) override;
    void releaseResources() override {hostState.store(magneto::transport::HostState::unavailable,std::memory_order_relaxed);}
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    void processBlockBypassed(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    bool isBusesLayoutSupported(const BusesLayout&) const override;
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return getLatencySamples()>0?.06:0.0; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}
    void getStateInformation(juce::MemoryBlock&) override;
    void setStateInformation(const void*, int) override;
    juce::AudioProcessorValueTreeState parameters;
    magneto::transport::HostState hostTransport() const noexcept {return hostState.load(std::memory_order_relaxed);}
    std::atomic<magneto::transport::HostState> hostState{magneto::transport::HostState::unavailable};
    float slotMeter(int slot,bool post) const noexcept {return slotLevels[slot][post?1:0].load(std::memory_order_relaxed);}
    static juce::String slotId(int slot,const char* key){return "slot"+juce::String(slot+1)+"_"+key;}
    float meter(int channel, bool post) const noexcept { return (post ? outputMeter[channel] : inputMeter[channel]).load(std::memory_order_relaxed); }
    float peak(int channel) const noexcept{return outputPeak[channel].load(std::memory_order_relaxed);}
    float crest() const noexcept{return crestDb.load(std::memory_order_relaxed);}
    float stereoCorrelation() const noexcept{return correlation.load(std::memory_order_relaxed);}
    bool spectrumFrame(magneto::analysis::Frame& f) const noexcept{return spectrumCapture.snapshot(f);}
private:
    magneto::analysis::Capture spectrumCapture;
    std::atomic<float>* deltaParam=nullptr;
    juce::SmoothedValue<float> deltaFade;
    std::atomic<float> outputPeak[2]{},crestDb{0},correlation{0};
    static juce::AudioProcessorValueTreeState::ParameterLayout layout();
    std::atomic<float>* input = nullptr;
    std::atomic<float>* output = nullptr;
    std::atomic<float>* mix = nullptr;
    std::atomic<float> inputMeter[2]{}, outputMeter[2]{};
    std::atomic<float>* width = nullptr,* masterActive = nullptr,* routing = nullptr,* protection = nullptr;
    std::atomic<float>* routeBalance=nullptr,* routeDirect=nullptr;
    juce::SmoothedValue<float> activeFade, routingFade, protectionFade,balanceFade,directFade;
    struct SlotDSP {std::atomic<float>* in=nullptr,* drive=nullptr,* out=nullptr,* wet=nullptr,* enabled=nullptr,* model=nullptr,* speed=nullptr;juce::SmoothedValue<float> a,b,c,d,e;};
    std::array<SlotDSP,8> slotDSP;
    std::array<std::array<std::array<magneto::magnetic::ModelTransition,2>,2>,8> experimentalStages;
    std::array<int,8> experimentalModels{};
    magneto::magnetic::PreparedStageBank preparedStageBank;
    magneto::magnetic::TransitionBudget transitionBudget;
    friend struct MagnetoNativeQA;
    std::atomic<float>* experimentalParam=nullptr,* magneticNoiseParam=nullptr;
    juce::SmoothedValue<float> experimentalFade,magneticNoiseFade;
    double experimentalRate=48000;
    int oversamplingFactor=1;
    std::atomic<float>* oversamplingParam=nullptr;
    std::array<std::array<std::array<magneto::magnetic::FixedDelay<48>,2>,2>,8> legacyDelays;
    std::array<magneto::magnetic::FixedDelay<192>,2> parallelAlignA,parallelAlignB;
    std::array<magneto::magnetic::FixedDelay<384>,2> rackDryDelay,rackDirectDelay;
    magneto::magnetic::AlignedWowFlutter wowWet,wowDry;
    std::atomic<float>* wowModeParam=nullptr,*wowDepthParam=nullptr;
    juce::SmoothedValue<float> wowDepthFade;
    bool wowPrepared=false;
    std::atomic<float>* mechanicalParam=nullptr;
    std::array<juce::SmoothedValue<double>,4> mechanicalSmooth;
    magneto::magnetic::MechanicalProfile mechanicalTarget() const noexcept;
    void updateMechanicalTarget(bool immediate) noexcept;
    void prepareExperimentalSlot(int slot,int model) noexcept;
    void processInternal(juce::AudioBuffer<float>&,bool hostBypass);
    magneto::mod::LFO lfo;
    std::atomic<float>* modRate=nullptr,*modDepth=nullptr,*modShape=nullptr;
    std::array<std::atomic<float>*,8> modRoutes{};
    juce::SmoothedValue<float> modRateSmooth,modDepthSmooth,modWaveSmooth;
    std::array<juce::SmoothedValue<float>,8> modRouteSmooth;
    std::atomic<float> slotLevels[8][2]{};

    juce::SmoothedValue<float> inputGain, outputGain, blend, stereoWidth;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MagnetoProcessor)
};
