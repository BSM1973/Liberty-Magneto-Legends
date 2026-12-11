#pragma once
#include "PluginProcessor.h"
#include <array>
#include <vector>
#include "UI/Faceplate.h"
#include "Rack/VisualProfile.h"
#include "Rack/History.h"
#include "Analysis/Advisor.h"
class MagnetoEditor final : public juce::AudioProcessorEditor, private juce::Timer, private juce::ScrollBar::Listener, private juce::ListBoxModel {
public:
 explicit MagnetoEditor(MagnetoProcessor&);
 ~MagnetoEditor() override {stopTimer();browserList.setModel(nullptr);if(slotEditorCallout)slotEditorCallout->exitModalState(0);slotEditorCallout.reset();slotEditorContent.reset();setLookAndFeel(nullptr);}
 void paint(juce::Graphics&) override;
 void resized() override;
 void mouseWheelMove(const juce::MouseEvent&,const juce::MouseWheelDetails&) override;
 // Shared message-thread transport step used by the timer and native QA capture.
 void advanceVisualTransport(double seconds);
private:
 friend struct MagnetoNativeQA;
 void timerCallback() override;
 MagnetoProcessor& processor;
 std::array<juce::TextButton,10> tabs;
 std::array<juce::Slider,4> knobs;
 std::array<juce::Label,4> labels;
 using Attachment=juce::AudioProcessorValueTreeState::SliderAttachment;
 std::array<std::unique_ptr<Attachment>,4> attachments;
 juce::ComboBox masterRouting;
 juce::TextButton protect{juce::String::fromUTF8(u8"PROT\u00c9GER")};
 std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> routingLink;
 std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> protectionLink;
 std::array<float,4> vu{};
 std::array<std::array<float,2>,8> slotVu{};
 struct Card {
  juce::ComboBox machine,speed;
  juce::TextButton power, menu{"..."}, edit{juce::String::fromUTF8(u8"\u00c9diter")}, replace{juce::String::fromUTF8(u8"\u2194")};
  std::array<juce::Slider,4> controls;
  std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> powerLink;
  std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> modelLink,speedLink;
  std::array<std::unique_ptr<Attachment>,4> links;
  magneto::transport::Reels reels;
 };
 magneto::ui::AnalogLook analogLook;
 juce::TooltipWindow helpTips{nullptr,650};
 std::array<Card,8> cards;
 juce::TextButton play{"Play"},stop{"Stop"},pause{"Pause"},rewind{"Rewind"},fast{"Forward"};
 magneto::transport::Mode transportMode=magneto::transport::Mode::stop;
 juce::TextButton hostSync{"HOST SYNC"};
 std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> syncLink;
 double lastTick=0;
 void showRack();
 juce::TextEditor machineSearch;
 juce::ComboBox machineTarget;
 std::array<juce::TextButton,11> machineCategories;
 std::array<juce::TextButton,6> machineLoad,machineHistory;
 juce::ComboBox historyModel;
 void paintHistory(juce::Graphics&,juce::Rectangle<int>);
 void openHistory(int id);
 juce::ScrollBar machineScroll{true};
 void scrollBarMoved(juce::ScrollBar*,double) override;
 juce::TextButton machinePrev{"<"},machineNext{">"};
 std::vector<int> machineMatches;
 int machineCategory=-1,machinePage=0;
 void refreshMachines(bool resetPage);
 void layoutMachines();
 void paintMachines(juce::Graphics&,juce::Rectangle<int>);
 juce::Rectangle<int> machineCard(int index) const;
 void loadMachine(int id);
 juce::ComboBox labSlot,labSpeed;
 juce::TextButton labActive{"ACTIF"},labReplace{"Remplacer"};
 std::array<juce::Slider,4> labKnobs;
 std::array<juce::Label,4> labLabels;
 std::array<std::unique_ptr<Attachment>,4> labLinks;
 std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> labSpeedLink;
 std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> labActiveLink;
 void bindLab();
 void layoutLab();
 void paintLab(juce::Graphics&,juce::Rectangle<int>);
 juce::ToggleButton settingsAnimations{juce::String::fromUTF8(u8"Animations m\u00e9caniques")},settingsProtection{"Protection de sortie"},settingsMagnetic{juce::String::fromUTF8(u8"DSP magn\u00e9tique exp\u00e9rimental \u00d71")},settingsNoise{juce::String::fromUTF8(u8"Souffle magn\u00e9tique")},settingsWow{"Wow & Flutter (relance audio)"},settingsPersonality{juce::String::fromUTF8(u8"Profils m\u00e9caniques")};
 juce::Slider settingsWowDepth;
 juce::ComboBox settingsOversampling;
 std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> settingsOversamplingLink;
 std::unique_ptr<Attachment> settingsWowDepthLink;
 std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> animationLink,settingsProtectionLink,settingsMagneticLink,settingsNoiseLink,settingsWowLink,settingsPersonalityLink;
 juce::ComboBox languageChoice;
 bool english=false;
 juce::String tr(const char* fr,const char* en) const {return juce::String::fromUTF8(english?en:fr);}
 void applyLanguage(bool useEnglish,bool persist);
 void layoutSettings();void paintSettings(juce::Graphics&,juce::Rectangle<int>);
 juce::ComboBox presetLabSlot;
 juce::TextButton captureA{"Capturer A"},captureB{"Capturer B"},listenA{juce::String::fromUTF8(u8"\u00c9couter A")},listenB{juce::String::fromUTF8(u8"\u00c9couter B")},variation{juce::String::fromUTF8(u8"G\u00e9n\u00e9rer une variation")};
 juce::ToggleButton lockMix{juce::String::fromUTF8(u8"Verrouiller le m\u00e9lange")};
 juce::Slider morph,variationIntensity;
 std::array<float,4> labA{},labB{};
 bool hasLabA=false,hasLabB=false;
 std::array<float,4> readLabValues() const;
 void applyLabValues(const std::array<float,4>&);
 void captureLab(bool b);void morphLab();void varyLab();
 void layoutPresetLab();void paintPresetLab(juce::Graphics&,juce::Rectangle<int>);
 juce::TextButton deltaButton{"Delta"};
 std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> deltaLink;
 magneto::analysis::Bins spectrumBins{};
 void layoutAnalyzers();
 void paintAnalyzers(juce::Graphics&,juce::Rectangle<int>);
 juce::ComboBox advisorSlot,advisorGoal;
 juce::TextButton analyzeButton{"Analyser"};
 std::array<juce::TextButton,3> applyAdvice;
 magneto::advisor::Advice advice{};
 void analyzeSignal();void applySuggestion(int);void layoutAdvisor();void paintAdvisor(juce::Graphics&,juce::Rectangle<int>);
 juce::ComboBox routeMode,routeSlot;
 juce::TextButton routeActive{"Alimentation"},routeEdit{"Edit"};
 std::array<juce::Slider,2> routeKnobs,routeGlobal;
 std::array<std::unique_ptr<Attachment>,2> routeGlobalLinks;
 std::array<std::unique_ptr<Attachment>,2> routeLinks;
 std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> routeActiveLink;
 std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> routeModeLink;
 void bindRoute();void layoutRoute();void paintRoute(juce::Graphics&,juce::Rectangle<int>);
 juce::ComboBox lfoShape;
 std::array<juce::Slider,2> lfoKnobs;
 std::array<juce::Slider,8> lfoMatrix;
 std::array<std::unique_ptr<Attachment>,2> lfoLinks;
 std::array<std::unique_ptr<Attachment>,8> lfoMatrixLinks;
 std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> lfoShapeLink;
 int modulationPreviewShape=-1;
 void refreshModulationPreview();
 juce::Rectangle<int> modulationGraphBounds() const;
 void layoutModulation();void paintModulation(juce::Graphics&,juce::Rectangle<int>);
 void showSlotMenu(int slot);
 void showSlotEditor(int slot);
 std::unique_ptr<juce::Component> slotEditorContent;
 std::unique_ptr<juce::CallOutBox> slotEditorCallout;
 void applySlotAction(int slot,int action);
 void copySlot(int from,int to);
 void setSlotValue(int slot,const char* key,float value);
 juce::ComboBox preset;
 juce::TextEditor presetSearch;
 juce::TextButton searchPreset{"?"}, favourite{"*"}, undo{"<"}, redo{">"}, active{"ACTIF"};
 std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> activeLink;
 std::array<bool,406> favourites{};
 std::vector<juce::ValueTree> undoStates,redoStates;
 void checkpoint();
 void restoreHistory(bool forward);
 void refreshPresetList();
 struct BrowserPanel final : juce::Component {
  void paint(juce::Graphics& g) override {g.fillAll(juce::Colour(0xff101b2d));g.setColour(juce::Colour(0xffc9a45c));g.drawRect(getLocalBounds(),1);}
 } browserPanel;
 struct BrowserEntry {int id=0,category=0;juce::String name,tags;juce::File file;bool fav=false;};
 juce::ComboBox browserSource,browserCategory,browserTag;
 juce::TextEditor browserSearch,browserName,browserTags;
 juce::Label browserTitle,browserCount,browserStatus;
 juce::TextButton browserClose,browserLoad,browserFavourite,browserSave;
 juce::File browserDirectory;
 std::vector<BrowserEntry> browserEntries;
 juce::StringArray browserTagKeys;
 juce::ListBox browserList{"Preset browser",nullptr};
 void initBrowser();
 void layoutBrowser();
 void openBrowser(bool open);
 void refreshBrowser();
 void translateBrowser();
 void loadBrowserSelection();
 void toggleBrowserFavourite();
 bool saveNamedPreset();
 int getNumRows() override {return int(browserEntries.size());}
 void paintListBoxItem(int,juce::Graphics&,int,int,bool) override;
 void listBoxItemDoubleClicked(int,const juce::MouseEvent&) override {loadBrowserSelection();}
 void returnKeyPressed(int) override {loadBrowserSelection();}
 void selectedRowsChanged(int) override;
 void readFavourites();
 void saveFavourites();
 juce::TextButton prevPreset{"<"},nextPreset{">"},savePreset{"Sauver"},ab{"A / B"},copyAB{"Copier"};
 juce::ValueTree snapshotA,snapshotB;
 bool bankB=false;
 void stepPreset(int direction);
 void loadPreset(int index);
 void saveUserPreset();
 void loadUserPreset();
 int page=0;
 JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MagnetoEditor)
};
