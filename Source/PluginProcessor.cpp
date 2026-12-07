#include "PluginProcessor.h"
#include "PluginEditor.h"
#include "GainMath.h"
MagnetoProcessor::MagnetoProcessor()
    : AudioProcessor(BusesProperties().withInput("Input", juce::AudioChannelSet::stereo(), true).withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      parameters(*this, nullptr, "MAGNETO_STATE", layout()) {
    input = parameters.getRawParameterValue("input");
    output = parameters.getRawParameterValue("output");
    mix = parameters.getRawParameterValue("mix");
    width = parameters.getRawParameterValue("width");
}
juce::AudioProcessorValueTreeState::ParameterLayout MagnetoProcessor::layout() {
    juce::AudioProcessorValueTreeState::ParameterLayout p;
    p.add(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID{"input",1}, "Input", juce::NormalisableRange<float>{-24.f,24.f,0.1f},0.f));
    p.add(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID{"output",1}, "Output", juce::NormalisableRange<float>{-24.f,24.f,0.1f},0.f));
    p.add(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID{"mix",1}, "Mix", juce::NormalisableRange<float>{0.f,100.f,0.1f},100.f));
    p.add(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID{"width",1}, "Width", juce::NormalisableRange<float>{0.f,200.f,0.1f},100.f));
    return p;
}
bool MagnetoProcessor::isBusesLayoutSupported(const BusesLayout& b) const {
    const auto out = b.getMainOutputChannelSet();
    return (out == juce::AudioChannelSet::mono() || out == juce::AudioChannelSet::stereo()) && out == b.getMainInputChannelSet();
}
void MagnetoProcessor::prepareToPlay(double rate, int) {
    inputGain.reset(rate, 0.02); outputGain.reset(rate, 0.02); blend.reset(rate, 0.02); stereoWidth.reset(rate,0.02);
    inputGain.setCurrentAndTargetValue(magneto::dbToLinear(input->load()));
    outputGain.setCurrentAndTargetValue(magneto::dbToLinear(output->load()));
    blend.setCurrentAndTargetValue(mix->load()*0.01f); stereoWidth.setCurrentAndTargetValue(width->load()*.01f);
    for(int c=0;c<2;++c){inputMeter[c].store(0);outputMeter[c].store(0);}
}
void MagnetoProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&) {
    juce::ScopedNoDenormals noDenormals;
    for (int c=getTotalNumInputChannels(); c<buffer.getNumChannels(); ++c) buffer.clear(c,0,buffer.getNumSamples());
    inputGain.setTargetValue(magneto::dbToLinear(input->load()));
    outputGain.setTargetValue(magneto::dbToLinear(output->load()));
    blend.setTargetValue(mix->load()*0.01f);
    const int channels = juce::jmin(buffer.getNumChannels(), getTotalNumInputChannels());
    double sumIn[2]{}, sumOut[2]{};
    stereoWidth.setTargetValue(width->load()*.01f);
    auto data = buffer.getArrayOfWritePointers();
    for (int i=0; i<buffer.getNumSamples(); ++i) {
        const float in = inputGain.getNextValue(), out = outputGain.getNextValue(), m = blend.getNextValue();
        for (int c=0; c<channels; ++c) {
            const float dry=data[c][i];
            sumIn[c]+=double(dry)*dry;
            data[c][i]=magneto::mix(dry,dry*in,m)*out;
        }
        const float w=stereoWidth.getNextValue();
        if(channels==2){float mid=(data[0][i]+data[1][i])*.5f, side=(data[0][i]-data[1][i])*.5f*w;data[0][i]=mid+side;data[1][i]=mid-side;}
        for(int c=0;c<channels;++c)sumOut[c]+=double(data[c][i])*data[c][i];
    }
    const int n=juce::jmax(1,buffer.getNumSamples());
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
