#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"
#include "../UI/MinecraftLook.h"\n#include "../UI/AnimatedGifBackground.h"

class MinecraftCraftLookAndFeel final : public juce::LookAndFeel_V4 {
public:
    void drawButtonBackground(juce::Graphics&, juce::Button&, const juce::Colour&,
                              bool isMouseOver, bool isButtonDown) override;
    void drawButtonText(juce::Graphics&, juce::TextButton&, bool, bool) override;
    void drawRotarySlider(juce::Graphics&, int, int, int, int, float, float, float,
                          juce::Slider&) override;
};

class CraftRecipePicker final : public juce::Component {
public:
    explicit CraftRecipePicker(MinecraftLook& assets) : look(assets) {}
    std::function<void(int)> onSelect;
    void paint(juce::Graphics&) override;
    void mouseUp(const juce::MouseEvent&) override;
private:
    MinecraftLook& look;
};

class CrayLdrCraftAudioProcessorEditor final : public juce::AudioProcessorEditor,
                                               private juce::Timer {
public:
    explicit CrayLdrCraftAudioProcessorEditor(CrayLdrCraftAudioProcessor&);
    ~CrayLdrCraftAudioProcessorEditor() override;
    void paint(juce::Graphics&) override;
    void resized() override;
    void mouseDown(const juce::MouseEvent&) override;
    void mouseDrag(const juce::MouseEvent&) override;
    void mouseUp(const juce::MouseEvent&) override;
    void mouseMove(const juce::MouseEvent&) override;
    void mouseExit(const juce::MouseEvent&) override;

private:
    struct Particle { float x=0, y=0, vx=0, vy=0, life=0; };
    CrayLdrCraftAudioProcessor& processor;
    MinecraftLook look;\n    AnimatedGifBackground gifBackground;
    MinecraftCraftLookAndFeel minecraftLookAndFeel;
    juce::Label title, recipe, status, meterLabel, mixLabel;
    juce::TextButton craftButton{"CRAFT"}, comboButton{"RECIPES"},
                     clearButton{"CLEAR"}, bypassButton{"BYPASS"},
                     soundButton{"SOUND ON"};
    juce::Slider wet;
    CraftRecipePicker recipePicker{look};
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> wetAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> bypassAttachment;
    std::array<juce::Rectangle<int>,9> cells{}, inventoryCells{};
    std::array<Particle,24> particles{};
    int dragIngredient=0, hoverCell=-1, hoverInventory=-1;
    craft::Ingredient hoveredIngredient=craft::Ingredient::none;
    craft::Ingredient selectedIngredient=craft::Ingredient::none;
    bool hoveringResult=false;
    juce::String statusMessage;
    float craftFlash=0.0f;
    float worldPhase=0.0f;
    bool soundEnabled=true;
    void refreshRecipe();
    void spawnCraftBurst();
    void playUiSound(int type);
    void timerCallback() override;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(CrayLdrCraftAudioProcessorEditor)
};