#pragma once
#include "PluginProcessor.h"
#include "UI/Faceplate.h"
#include <array>
class MagnetoEditor final : public juce::AudioProcessorEditor, private juce::Timer {
public:
    explicit MagnetoEditor(MagnetoProcessor&);
    ~MagnetoEditor() override {stopTimer();setLookAndFeel(nullptr);}
    void paint(juce::Graphics&) override;
    void resized() override;
private:
    void timerCallback() override;
    magneto::ui::AnalogLook analogLook;
    std::array<magneto::transport::Reels,8> reels;
    juce::TextButton play{"LECTURE"}, stop{"ARRÊT"}, rewind{"RETOUR"}, fast{"AVANCE"};
    juce::ComboBox speed;
    double lastTick=0;
    juce::Slider input, mix, output;
    juce::Label inputLabel, mixLabel, outputLabel;
    using Attachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    std::unique_ptr<Attachment> inputAttachment, mixAttachment, outputAttachment;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MagnetoEditor)
};
