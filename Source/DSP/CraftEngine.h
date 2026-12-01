#pragma once
#include <JuceHeader.h>
#include <atomic>
#include "../Crafting/RecipeBook.h"
class CraftEngine {
public:
 void prepare(double sr,int maxBlock,int channels);
 void setChain(const std::array<craft::Ingredient,9>& slots);
 void setWet(float v){wet.store(juce::jlimit(0.0f,1.0f,v));}
 void setOutput(float v){output.store(juce::jlimit(0.0f,8.0f,v));}
 void process(juce::AudioBuffer<float>&);
private:
 struct State {float z1=0,env=0,phase=0;int delayWrite=0;std::array<float,96000> delay{};};
 std::array<std::atomic<int>,9> chain{};std::array<State,2> state{};
 double sampleRate=44100.0;std::atomic<float> wet{1.0f},output{1.0f};float smoothedWet=1.0f,smoothedOutput=1.0f;
 void processSample(float&,State&,craft::Ingredient);
};
