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
 juce::Label title,recipe,help;juce::TextButton craftButton{"CRAFT"},clearButton{"CLEAR"},playButton{"PLAY"},editButton{"EDIT CRAFT"},bypassButton{"BYPASS"};
 juce::Slider wet,output;juce::Label wetLabel,outLabel,meterLabel;std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> wetAttachment,outputAttachment;std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> bypassAttachment;
 std::array<juce::Rectangle<int>,9> cells{},inventoryCells{};
 int dragIngredient=0,hoverCell=-1;bool editMode=false;
 void timerCallback()override;void mouseDown(const juce::MouseEvent&)override;void mouseDrag(const juce::MouseEvent&)override;void mouseUp(const juce::MouseEvent&)override;void mouseMove(const juce::MouseEvent&)override;
 void drawIngredient(juce::Graphics&,juce::Rectangle<float>,craft::Ingredient,bool dragged=false);
 JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(CrayLdrCraftAudioProcessorEditor)
};
