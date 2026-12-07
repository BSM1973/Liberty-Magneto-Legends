#pragma once
#include "PluginProcessor.h"
#include <array>
class MagnetoEditor final : public juce::AudioProcessorEditor, private juce::Timer {
public:
 explicit MagnetoEditor(MagnetoProcessor&);
 ~MagnetoEditor() override {stopTimer();}
 void paint(juce::Graphics&) override;
 void resized() override;
private:
 void timerCallback() override;
 MagnetoProcessor& processor;
 std::array<juce::TextButton,10> tabs;
 std::array<juce::Slider,4> knobs;
 std::array<juce::Label,4> labels;
 using Attachment=juce::AudioProcessorValueTreeState::SliderAttachment;
 std::array<std::unique_ptr<Attachment>,4> attachments;
 std::array<float,4> vu{};
 int page=0;
 JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MagnetoEditor)
};
