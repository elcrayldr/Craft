#include "../Source/DSP/CraftEngine.h"
#include <iostream>
#include <memory>
#include <cmath>
#include <array>
#include <algorithm>
int main(){
 using craft::Ingredient;
 int failures=0;
 const std::array<Ingredient,9> types{{Ingredient::pitch,Ingredient::filter,Ingredient::reverb,Ingredient::delay,Ingredient::chorus,Ingredient::distortion,Ingredient::saturation,Ingredient::noise,Ingredient::compressor}};
 for(double sr:{44100.0,48000.0,96000.0,192000.0}){
  auto engine=std::make_unique<CraftEngine>();engine->prepare(sr,512,2);
  for(auto type:types){
   std::array<Ingredient,9> chain{};chain[0]=type;engine->setChain(chain);
   CraftEngine::ModuleParams p;p.amount=0.72f;p.rate=0.42f;p.tone=0.68f;p.feedback=0.45f;p.mix=0.85f;p.enabled=true;engine->setModuleParams(0,p);
   juce::AudioBuffer<float> audio(2,4096);
   for(int ch=0;ch<2;++ch)for(int i=0;i<audio.getNumSamples();++i)audio.setSample(ch,i,0.12f*std::sin(2.0*juce::MathConstants<double>::pi*220.0*(double)i/sr));
   juce::MidiBuffer midi;engine->process(audio);
   for(int ch=0;ch<2;++ch)for(int i=0;i<audio.getNumSamples();++i)if(!std::isfinite(audio.getSample(ch,i))){std::cerr<<"Non-finite DSP output at "<<sr<<" Hz, ingredient "<<(int)type<<"\n";++failures;ch=2;break;}
  }
 }
 {
  auto engine=std::make_unique<CraftEngine>();engine->prepare(48000,256,2);std::array<Ingredient,9> empty{};engine->setChain(empty);
  juce::AudioBuffer<float> audio(2,256);for(int ch=0;ch<2;++ch)for(int i=0;i<256;++i)audio.setSample(ch,i,0.25f);
  engine->setWet(0.0f);engine->setOutput(1.0f);engine->setBypass(false);engine->process(audio);
  for(int ch=0;ch<2;++ch)for(int i=0;i<256;++i)if(std::abs(audio.getSample(ch,i)-0.25f)>1.0e-5f){std::cerr<<"Wet=0 did not null to dry\n";++failures;ch=2;break;}
 }
 {
  auto engine=std::make_unique<CraftEngine>();engine->prepare(48000,256,2);std::array<Ingredient,9> chain{};chain[0]=Ingredient::distortion;engine->setChain(chain);
  CraftEngine::ModuleParams p;p.amount=1.0f;p.enabled=false;engine->setModuleParams(0,p);
  juce::AudioBuffer<float> audio(2,256);for(int ch=0;ch<2;++ch)for(int i=0;i<256;++i)audio.setSample(ch,i,0.25f);
  engine->process(audio);for(int ch=0;ch<2;++ch)for(int i=0;i<256;++i)if(std::abs(audio.getSample(ch,i)-0.25f)>1.0e-5f){std::cerr<<"Disabled module altered signal\n";++failures;ch=2;break;}
 }
 {
  auto engine=std::make_unique<CraftEngine>();engine->prepare(48000,256,2);std::array<Ingredient,9> empty{};engine->setChain(empty);
  engine->setWet(1.0f);engine->setOutput(1.0f);engine->setBypass(false);
  juce::AudioBuffer<float> audio(2,256);for(int ch=0;ch<2;++ch)for(int i=0;i<256;++i)audio.setSample(ch,i,2.0f);
  engine->process(audio);for(int ch=0;ch<2;++ch)for(int i=0;i<256;++i)if(std::abs(audio.getSample(ch,i))>0.981f){std::cerr<<"Peak protection exceeded ceiling\n";++failures;ch=2;break;}
 }
 if(failures){std::cerr<<failures<<" DSP test(s) failed\n";return 1;}
 std::cout<<"All CRAFT DSP smoke tests passed\n";return 0;
}
