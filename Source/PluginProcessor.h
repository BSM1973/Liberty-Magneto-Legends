#pragma once
#include <JuceHeader.h>
class MagnetoProcessor final : public juce::AudioProcessor {
public:
    MagnetoProcessor();
    void prepareToPlay(double, int) override;
    void releaseResources() override {}
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    bool isBusesLayoutSupported(const BusesLayout&) const override;
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}
    void getStateInformation(juce::MemoryBlock&) override;
    void setStateInformation(const void*, int) override;
    juce::AudioProcessorValueTreeState parameters;
    float meter(int channel, bool post) const noexcept { return (post ? outputMeter[channel] : inputMeter[channel]).load(std::memory_order_relaxed); }
private:
    static juce::AudioProcessorValueTreeState::ParameterLayout layout();
    std::atomic<float>* input = nullptr;
    std::atomic<float>* output = nullptr;
    std::atomic<float>* mix = nullptr;
    std::atomic<float> inputMeter[2]{}, outputMeter[2]{};
    std::atomic<float>* width = nullptr;
    juce::SmoothedValue<float> inputGain, outputGain, blend, stereoWidth;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MagnetoProcessor)
};
