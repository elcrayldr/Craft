#include "CraftEngine.h"
#include <cmath>
void CraftEngine::prepare(double sr,int,int){sampleRate=juce::jlimit(8000.0,192000.0,sr);smoothedWet=wet.load();smoothedOutput=output.load();for(auto&s:state)s=State{};}
void CraftEngine::setChain(const std::array<craft::Ingredient,9>& slots){for(int i=0;i<9;++i)chain[(size_t)i].store((int)slots[(size_t)i],std::memory_order_relaxed);}
void CraftEngine::processSample(float& x,State&s,craft::Ingredient type){const float sr=(float)sampleRate;switch(type){
 case craft::Ingredient::filter:{float a=std::exp(-2.0f*juce::MathConstants<float>::pi*1800.0f/sr);s.z1=(1-a)*x+a*s.z1;x=s.z1;break;}
 case craft::Ingredient::delay:{int d=juce::jlimit(1,95999,(int)(0.28f*sr));float y=s.delay[(s.delayWrite-d+96000)%96000];s.delay[(size_t)s.delayWrite]=x+0.32f*y;s.delayWrite=(s.delayWrite+1)%96000;x+=0.28f*y;break;}
 case craft::Ingredient::reverb:{float y=x+s.z1*0.72f;s.z1=y*0.55f;x=0.72f*x+0.28f*y;break;}
 case craft::Ingredient::chorus:{s.phase+=2.0f*juce::MathConstants<float>::pi*0.23f/sr;if(s.phase>2*juce::MathConstants<float>::pi)s.phase-=2*juce::MathConstants<float>::pi;x+=std::sin(s.phase)*0.12f*s.z1;s.z1=x;break;}
 case craft::Ingredient::distortion:x=std::tanh(x*2.8f);break;
 case craft::Ingredient::saturation:x=std::tanh(x*1.45f)*0.92f;break;
 case craft::Ingredient::noise:s.phase+=1.0f;x+=std::sin(s.phase*12.9898f)*0.0007f;break;
 case craft::Ingredient::compressor:{float a=std::abs(x);s.env=0.995f*s.env+0.005f*a;float g=s.env>0.22f?0.22f/(s.env+1.0e-6f):1.0f;x*=g;break;}
 case craft::Ingredient::pitch:{int d=juce::jmax(1,(int)(0.018f*sr));float y=s.delay[(s.delayWrite-d+96000)%96000];s.delay[(size_t)s.delayWrite]=x;s.delayWrite=(s.delayWrite+1)%96000;x=0.82f*x+0.18f*y;break;}
 default:break;}if(!std::isfinite(x))x=0.0f;}
void CraftEngine::process(juce::AudioBuffer<float>& b){const int n=b.getNumSamples(),channels=b.getNumChannels();const float targetWet=wet.load(std::memory_order_relaxed),targetOutput=output.load(std::memory_order_relaxed);const float smooth=1.0f-std::exp(-1.0f/(0.010f*(float)sampleRate));for(int i=0;i<n;++i){smoothedWet+=(targetWet-smoothedWet)*smooth;smoothedOutput+=(targetOutput-smoothedOutput)*smooth;for(int c=0;c<channels;++c){float* p=b.getWritePointer(c);auto&st=state[(size_t)juce::jmin(c,1)];float dry=p[i],v=dry;for(int k=0;k<9;++k){auto id=chain[(size_t)k].load(std::memory_order_relaxed);if(id>0&&id<=9)processSample(v,st,(craft::Ingredient)id);}p[i]=(dry+(v-dry)*smoothedWet)*smoothedOutput;}}}
