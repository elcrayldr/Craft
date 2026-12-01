#include "../Source/DSP/CraftEngine.h"
#include <iostream>
#include <memory>
#include <cmath>
#include <array>
#include <algorithm>
#include <numeric>

static float renderDifference(craft::Ingredient type, const CraftEngine::ModuleParams& params) {
    constexpr double sr=48000.0;
    // CraftEngine owns large fixed reverb buffers; keep it off the small Windows test stack.
    auto engine = std::make_unique<CraftEngine>();
    engine->prepare(sr,512,1);
    std::array<craft::Ingredient,9> chain{}; chain[0]=type;
    engine->setChain(chain); engine->setModuleParams(0,params);
    engine->setWet(1.0f); engine->setOutput(1.0f); engine->setBypass(false);
    juce::AudioBuffer<float> audio(1,16384);
    for(int i=0;i<audio.getNumSamples();++i) {
        const double t=(double)i/sr;
        audio.setSample(0,i,0.55f*(float)std::sin(2.0*juce::MathConstants<double>::pi*440.0*t)
                            +0.16f*(float)std::sin(2.0*juce::MathConstants<double>::pi*3100.0*t));
    }
    std::vector<float> dry((size_t)audio.getNumSamples());
    for(int i=0;i<audio.getNumSamples();++i) dry[(size_t)i]=audio.getSample(0,i);
    engine->process(audio);
    double sum=0.0;
    for(int i=4096;i<audio.getNumSamples();++i) {
        const double d=(double)audio.getSample(0,i)-dry[(size_t)i];
        sum+=d*d;
    }
    return (float)std::sqrt(sum/(double)(audio.getNumSamples()-4096));
}

static float estimatePitchHz(const juce::AudioBuffer<float>& audio,double sr,float expectedHz) {
    const int end=audio.getNumSamples(),begin=end-16000;
    const int expectedLag=(int)std::round(sr/(double)expectedHz);
    const int firstLag=juce::jmax(2,(int)std::floor(expectedLag*0.90));
    const int lastLag=(int)std::ceil(expectedLag*1.10);
    double best=-1.0; int bestLag=0;
    for(int lag=firstLag;lag<=lastLag;++lag) {
        double corr=0.0,aa=0.0,bb=0.0;
        for(int i=begin;i<end-lag;++i) {
            const double a=audio.getSample(0,i),b=audio.getSample(0,i+lag);
            corr+=a*b;aa+=a*a;bb+=b*b;
        }
        const double norm=corr/std::sqrt(std::max(1.0e-20,aa*bb));
        if(norm>best){best=norm;bestLag=lag;}
    }
    return bestLag>0?(float)(sr/(double)bestLag):0.0f;
}

int runDspSmokeTests(){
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
   engine->process(audio);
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
 {
  // Every ingredient must create a measurable change, not merely remain finite.
  const std::array<Ingredient,9> types{{Ingredient::pitch,Ingredient::filter,Ingredient::reverb,
      Ingredient::delay,Ingredient::chorus,Ingredient::distortion,Ingredient::saturation,
      Ingredient::noise,Ingredient::compressor}};
  const std::array<float,9> amounts{{0.375f,0.72f,0.62f,0.42f,0.55f,0.28f,0.32f,0.18f,0.62f}};
  for(size_t i=0;i<types.size();++i) {
   CraftEngine::ModuleParams p;p.amount=amounts[i];p.rate=0.01f;p.tone=(types[i]==Ingredient::filter?0.12f:0.62f);
   p.feedback=0.45f;p.mix=1.0f;p.enabled=true;
   const float diff=renderDifference(types[i],p);
   if(!(diff>0.0001f)){std::cerr<<"Ingredient produced no measurable audio change: "<<(int)types[i]<<" diff="<<diff<<"\n";++failures;}
  }
 }
 {
  // Verify the exact semitone intervals used by Pitch alone and its three recipes.
  constexpr double sr=48000.0;
  const std::array<float,3> amounts{{0.375f,0.2916667f,0.7916667f}};
  const std::array<float,3> expected{{369.994f,329.628f,659.255f}};
  for(size_t n=0;n<amounts.size();++n) {
   // Keep the large DSP state on the heap to avoid Windows stack exhaustion.
   auto engine=std::make_unique<CraftEngine>();engine->prepare(sr,512,1);
   std::array<Ingredient,9> chain{};chain[0]=Ingredient::pitch;engine->setChain(chain);
   CraftEngine::ModuleParams p;p.amount=amounts[n];p.mix=1.0f;p.enabled=true;engine->setModuleParams(0,p);
   juce::AudioBuffer<float> audio(1,48000);
   for(int i=0;i<audio.getNumSamples();++i)
    audio.setSample(0,i,0.5f*(float)std::sin(2.0*juce::MathConstants<double>::pi*440.0*(double)i/sr));
   engine->process(audio);
   const float measured=estimatePitchHz(audio,sr,expected[n]);
   if(std::abs(measured-expected[n])>10.0f){std::cerr<<"Pitch interval incorrect: expected "<<expected[n]<<" Hz, measured "<<measured<<" Hz\n";++failures;}
  }
 }
 if(failures){std::cerr<<failures<<" DSP test(s) failed\n";return 1;}
 std::cout<<"All CRAFT DSP smoke tests passed\n";return 0;
}
