#pragma once
#include <JuceHeader.h>
#include "../DSP/CraftEngine.h"
class CrayLdrCraftAudioProcessor final : public juce::AudioProcessor {
public:
 CrayLdrCraftAudioProcessor();
 void prepareToPlay(double,int) override;void releaseResources() override{}
 bool isBusesLayoutSupported(const BusesLayout&)const override;
 void processBlock(juce::AudioBuffer<float>&,juce::MidiBuffer&) override;
 juce::AudioProcessorEditor* createEditor() override;bool hasEditor()const override{return true;}
 const juce::String getName()const override{return "CRAY LDR CRAFT";}
 bool acceptsMidi()const override{return false;}bool producesMidi()const override{return false;}bool isMidiEffect()const override{return false;}
 double getTailLengthSeconds()const override{return 4.0;}
 int getNumPrograms()override{return 1;}int getCurrentProgram()override{return 0;}void setCurrentProgram(int)override{}const juce::String getProgramName(int)override{return {};}void changeProgramName(int,const juce::String&)override{}
 void getStateInformation(juce::MemoryBlock&)override;void setStateInformation(const void*,int)override;
 juce::AudioProcessorValueTreeState apvts;
 float getInputPeak()const{return inputPeak.load(std::memory_order_relaxed);}float getOutputPeak()const{return outputPeak.load(std::memory_order_relaxed);}
 juce::String getRecipeName()const{return craft::recipeFor(getSlots());}
 std::array<craft::Ingredient,9> getSlots()const;void setSlot(int,craft::Ingredient);void clearGrid();void applyRecipe();
 static juce::String moduleParamId(int slot,const juce::String& name){return "m"+juce::String(slot)+"_"+name;}
 void moveSlot(int from,int to);void swapSlots(int first,int second);
private:
 static juce::AudioProcessorValueTreeState::ParameterLayout createParams();
 void publishEngineState() noexcept;
 CraftEngine engine;
 std::array<std::atomic<float>*,9> slotRaw{};
 std::array<std::array<std::atomic<float>*,6>,9> moduleRaw{};
 std::atomic<float>* wetRaw=nullptr;std::atomic<float>* outputRaw=nullptr;std::atomic<float>* bypassRaw=nullptr;
 std::atomic<float> inputPeak{0.0f},outputPeak{0.0f};
 JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(CrayLdrCraftAudioProcessor)
};
