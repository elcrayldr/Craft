#pragma once
// CI verification: DSP and crafting smoke-test suite.
#include <JuceHeader.h>
#include <array>
#include <atomic>
#include <cstdint>
#include <vector>
#include "../Crafting/RecipeBook.h"
class CraftEngine {
public:
 struct ModuleParams { float amount=0.5f,rate=0.35f,tone=0.75f,feedback=0.3f,mix=1.0f;bool enabled=true; };
 void prepare(double sampleRate,int maximumBlockSize,int channels);
 void setChain(const std::array<craft::Ingredient,9>& slots) noexcept;
 void setModuleParams(int slot,const ModuleParams& params) noexcept;
 void setWet(float value) noexcept{wet.store(juce::jlimit(0.0f,1.0f,value),std::memory_order_relaxed);}
 void setOutput(float value) noexcept{output.store(juce::jlimit(0.0f,8.0f,value),std::memory_order_relaxed);}
 void setBypass(bool value) noexcept{bypass.store(value,std::memory_order_relaxed);}
 void process(juce::AudioBuffer<float>& buffer) noexcept;
private:
 static constexpr int maxSlots=9;
 struct ReverbState {std::array<std::array<float,8192>,4> comb{};std::array<int,4> combWrite{};std::array<std::array<float,2048>,2> diffuser{};std::array<int,2> diffuserWrite{};};
 struct ModuleState {std::vector<float> delay;int write=0;float filter=0.0f,envelope=0.0f,phase=0.0f,phase2=0.5f;float smoothAmount=0.5f,smoothRate=0.35f,smoothTone=0.75f,smoothFeedback=0.3f,smoothMix=1.0f;uint32_t rng=0x9e3779b9u;ReverbState reverb;};
 std::array<std::array<ModuleState,maxSlots>,2> states;
 std::array<std::atomic<int>,maxSlots> chain{};
 std::array<std::array<std::atomic<float>,6>,maxSlots> params{};
 std::atomic<float> wet{1.0f},output{1.0f};std::atomic<bool> bypass{false};
 double sr=44100.0;float smoothedWet=1.0f,smoothedOutput=1.0f,smoothedBypass=0.0f;std::array<float,2> limiterGain{{1.0f,1.0f}};
 void processModule(float&,ModuleState&,craft::Ingredient,const ModuleParams&) noexcept;
 float nextNoise(ModuleState&) noexcept;
};
