#pragma once
#include <JuceHeader.h>
#include "../Crafting/RecipeBook.h"

class MinecraftLook {
public:
 bool loadFrom(const juce::File& root);
 void drawWorkbench(juce::Graphics&,juce::Rectangle<float>)const;
 void drawSlot(juce::Graphics&,juce::Rectangle<float>,bool selected=false)const;
 void drawIngredientIcon(juce::Graphics&,juce::Rectangle<float>,craft::Ingredient)const;
 void drawIdleLandscape(juce::Graphics&,juce::Rectangle<float>,float phase)const;
 bool hasOriginalGui()const{return crafting.isValid();}
 bool hasOriginalItems()const;
private:
 juce::Image crafting,inventory,slot;
 juce::Image oakLeaves,oakLog,grassSide,shortGrass;
 std::array<juce::Image,10> items;
};