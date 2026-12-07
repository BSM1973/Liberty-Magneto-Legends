#pragma once
#include "PluginProcessor.h"
class MagnetoEditor final : public juce::AudioProcessorEditor {
public:
    explicit MagnetoEditor(MagnetoProcessor&);
    void paint(juce::Graphics&) override;
    void resized() override;
private:
    juce::Slider input, mix, output;
    juce::Label inputLabel, mixLabel, outputLabel;
    using Attachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    std::unique_ptr<Attachment> inputAttachment, mixAttachment, outputAttachment;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MagnetoEditor)
};
