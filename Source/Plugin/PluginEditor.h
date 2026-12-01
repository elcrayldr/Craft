#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"
#include "../UI/MinecraftLook.h"
class CrayLdrCraftAudioProcessorEditor final:public juce::AudioProcessorEditor,private juce::Timer{
public:
 explicit CrayLdrCraftAudioProcessorEditor(CrayLdrCraftAudioProcessor&);
 void paint(juce::Graphics&)override;void resized()override;
private:
 CrayLdrCraftAudioProcessor& processor;MinecraftLook look;
 juce::Label title,recipe,help,meterLabel,moduleTitle;
 juce::TextButton craftButton{"CRAFT"},clearButton{"CLEAR"},playButton{"PLAY"},editButton{"EDIT CRAFT"},bypassButton{"BYPASS"},moveEarlier{"MOVE LEFT"},moveLater{"MOVE RIGHT"};
 juce::ToggleButton moduleEnabled{"MODULE ON"};
 juce::Slider wet,output;
 juce::Label wetLabel,outLabel;
 std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> wetAttachment,outputAttachment;
 std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> bypassAttachment,moduleEnabledAttachment;
 std::array<juce::Slider,5> moduleSliders;
 std::array<juce::Label,5> moduleLabels;
 std::array<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>,5> moduleAttachments;
 std::array<juce::Rectangle<int>,9> cells{},inventoryCells{};
 int dragIngredient=0,hoverCell=-1,hoverInventory=-1,selectedSlot=0;bool editMode=false;
 void refreshModuleAttachments();
 void timerCallback()override;void mouseDown(const juce::MouseEvent&)override;void mouseDrag(const juce::MouseEvent&)override;void mouseUp(const juce::MouseEvent&)override;void mouseMove(const juce::MouseEvent&)override;
 JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(CrayLdrCraftAudioProcessorEditor)
};
