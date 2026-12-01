#pragma once
// CI verification branch for the corrected embedded Minecraft payload.
#include <JuceHeader.h>
#include "../Crafting/RecipeBook.h"
class MinecraftLook {
public:
 bool loadFrom(const juce::File& root);
 void drawWorkbench(juce::Graphics&,juce::Rectangle<float>)const;
 void drawSlot(juce::Graphics&,juce::Rectangle<float>,bool selected=false)const;
 void drawIngredientIcon(juce::Graphics&,juce::Rectangle<float>,craft::Ingredient)const;
 bool hasOriginalGui()const{return crafting.isValid();}
 bool hasOriginalItems()const;
private:
 juce::Image crafting,inventory,slot;
 std::array<juce::Image,10> items;
};
