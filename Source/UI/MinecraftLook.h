#pragma once
#include <JuceHeader.h>
class MinecraftLook {
public:
 bool loadFrom(const juce::File& root);
 void drawWorkbench(juce::Graphics&,juce::Rectangle<float>)const;
 void drawSlot(juce::Graphics&,juce::Rectangle<float>,bool selected=false)const;
 bool hasOriginalGui()const{return crafting.isValid();}
private:juce::Image crafting,inventory,slot;
};
