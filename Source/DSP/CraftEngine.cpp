#include "CraftEngine.h"
#include <cmath>
namespace {constexpr float pi=juce::MathConstants<float>::pi;inline float clamp01(float x){return juce::jlimit(0.0f,1.0f,x);} }
void CraftEngine::prepare(double sampleRate,int,int){
 sr=juce::jlimit(8000.0,192000.0,sampleRate);const auto delaySize=(size_t)juce::jmax(4096.0,sr*1.5+8.0);
 for(auto& channel:states)for(auto& module:channel){module.delay.assign(delaySize,0.0f);module.write=0;module.filter=0;module.envelope=0;module.phase=0;module.phase2=0.5f;module.smoothAmount=0.5f;module.smoothRate=0.35f;module.smoothTone=0.75f;module.smoothFeedback=0.3f;module.smoothMix=1.0f;module.rng=0x9e3779b9u;module.reverb=ReverbState{};}
 for(auto& module:states[1])module.phase=juce::MathConstants<float>::halfPi;
 smoothedWet=wet.load();smoothedOutput=output.load();smoothedBypass=bypass.load()?1.0f:0.0f;limiterGain={{1.0f,1.0f}};
}
void CraftEngine::setChain(const std::array<craft::Ingredient,9>& slots) noexcept{for(int i=0;i<maxSlots;++i)chain[(size_t)i].store((int)slots[(size_t)i],std::memory_order_relaxed);}
void CraftEngine::setModuleParams(int slot,const ModuleParams& p) noexcept{
 if(slot<0||slot>=maxSlots)return;const float v[6]={p.amount,p.rate,p.tone,p.feedback,p.mix,p.enabled?1.0f:0.0f};
 for(int i=0;i<6;++i)params[(size_t)slot][(size_t)i].store(v[i],std::memory_order_relaxed);
}
float CraftEngine::nextNoise(ModuleState& s) noexcept{s.rng^=s.rng<<13;s.rng^=s.rng>>17;s.rng^=s.rng<<5;return(float)(s.rng&0x00ffffffu)/8388607.5f-1.0f;}
void CraftEngine::processModule(float& x,ModuleState& s,craft::Ingredient type,const ModuleParams& p) noexcept{
 const float smooth=1.0f-std::exp(-1.0f/(0.010f*(float)sr));s.smoothAmount+=(clamp01(p.amount)-s.smoothAmount)*smooth;s.smoothRate+=(juce::jlimit(0.01f,1.0f,p.rate)-s.smoothRate)*smooth;s.smoothTone+=(clamp01(p.tone)-s.smoothTone)*smooth;s.smoothFeedback+=(juce::jlimit(0.0f,0.94f,p.feedback)-s.smoothFeedback)*smooth;s.smoothMix+=(clamp01(p.mix)-s.smoothMix)*smooth;const float amount=s.smoothAmount,rate=s.smoothRate,tone=s.smoothTone,feedback=s.smoothFeedback,moduleMix=s.smoothMix,dry=x;float y=x;const int size=(int)s.delay.size();
 switch(type){
 case craft::Ingredient::filter:{const float cutoff=200.0f*std::pow(80.0f,tone);const float a=std::exp(-2.0f*pi*juce::jlimit(40.0f,18000.0f,cutoff)/(float)sr);s.filter=(1-a)*x+a*s.filter;y=s.filter;break;}
 case craft::Ingredient::delay:{const float d=juce::jlimit(1.0f,(float)(size-2),juce::jmap(rate,0.06f,1.5f)*(float)sr);float pos=(float)s.write-d;while(pos<0)pos+=(float)size;const int i0=(int)pos%size,i1=(i0+1)%size;const float frac=pos-std::floor(pos),raw=s.delay[(size_t)i0]*(1-frac)+s.delay[(size_t)i1]*frac;const float cutoff=juce::jmap(tone,500.0f,16000.0f),a=std::exp(-2*pi*cutoff/(float)sr);s.filter=(1-a)*raw+a*s.filter;s.delay[(size_t)s.write]=x+s.filter*feedback;s.write=(s.write+1)%size;y=x+s.filter*(0.05f+amount*0.65f);break;}
 case craft::Ingredient::reverb:{
  static constexpr float times[4]={0.0297f,0.0371f,0.0411f,0.0437f};float sum=0;
  for(int i=0;i<4;++i){const int len=juce::jlimit(1,8191,(int)(times[i]*(float)sr));int& w=s.reverb.combWrite[(size_t)i];float& cell=s.reverb.comb[(size_t)i][(size_t)w];const float v=cell;cell=x+v*(0.58f+amount*0.25f);w=(w+1)%len;sum+=v;}
  y=x*(1-amount*0.45f)+sum*0.25f*amount;
  for(int i=0;i<2;++i){int& w=s.reverb.diffuserWrite[(size_t)i];auto& line=s.reverb.diffuser[(size_t)i];const int len=juce::jmax(1,(int)((0.0043f+0.0021f*i)*(float)sr));const float v=line[(size_t)w];const float z=y-v*0.5f;line[(size_t)w]=y+v*0.5f;w=(w+1)%juce::jmin(2048,len);y=z;}break;}
 case craft::Ingredient::chorus:{const float hz=juce::jmap(rate,0.08f,4.5f);s.phase+=2*pi*hz/(float)sr;if(s.phase>2*pi)s.phase-=2*pi;const float ms=juce::jmap(amount,2.0f,18.0f),d=juce::jlimit(1.0f,(float)(size-2),(ms+ms*0.8f*std::sin(s.phase))*.001f*(float)sr);float pos=(float)s.write-d;while(pos<0)pos+=(float)size;const int i0=(int)pos%size,i1=(i0+1)%size;const float frac=pos-std::floor(pos),tap=s.delay[(size_t)i0]*(1-frac)+s.delay[(size_t)i1]*frac;s.delay[(size_t)s.write]=x;s.write=(s.write+1)%size;y=x*(1-amount*0.35f)+tap*amount*0.55f;break;}
 case craft::Ingredient::pitch:{
  // Amount maps linearly from -12 to +12 semitones; 0.375 is -3 semitones.
  const float semitones=juce::jmap(amount,-12.0f,12.0f);
  if(std::abs(semitones)<0.05f){s.delay[(size_t)s.write]=x;s.write=(s.write+1)%size;y=x;break;}
  const float ratio=std::pow(2.0f,semitones/12.0f);
  constexpr float grainSeconds=0.075f,minimumDelaySeconds=0.018f;
  // Two Hann-windowed read heads overlap by 50%. The read-head slope is
  // (1-ratio), which produces the requested pitch direction without changing duration.
  s.phase+=1.0f/(grainSeconds*(float)sr);
  if(s.phase>=1.0f)s.phase-=1.0f;
  s.phase2=s.phase+0.5f;if(s.phase2>=1.0f)s.phase2-=1.0f;
  const float baseDelay=(minimumDelaySeconds+juce::jmax(0.0f,ratio-1.0f)*grainSeconds)*(float)sr;
  const float excursion=(1.0f-ratio)*grainSeconds*(float)sr;
  const float d0=baseDelay+excursion*s.phase;
  const float d1=baseDelay+excursion*s.phase2;
  auto read=[&](float d){float pos=(float)s.write-d;while(pos<0)pos+=(float)size;int i0=(int)pos%size,i1=(i0+1)%size;float f=pos-std::floor(pos);return s.delay[(size_t)i0]*(1-f)+s.delay[(size_t)i1]*f;};
  const float w0=0.5f-0.5f*std::cos(2*pi*s.phase);
  const float w1=0.5f-0.5f*std::cos(2*pi*s.phase2);
  const float sum=juce::jmax(0.001f,w0+w1);
  const float a=read(d0),b=read(d1);
  s.delay[(size_t)s.write]=x;s.write=(s.write+1)%size;
  y=(a*w0+b*w1)/sum;
  break;
 }
 case craft::Ingredient::distortion:y=std::tanh(x*juce::jmap(amount,1.0f,18.0f));break;
 case craft::Ingredient::saturation:{const float z=std::tanh(x*juce::jmap(amount,1.0f,7.0f));y=z/(1.0f+0.12f*std::abs(z));break;}
 case craft::Ingredient::noise:{const float noise=nextNoise(s),cutoff=juce::jmap(tone,500.0f,14000.0f),a=std::exp(-2*pi*cutoff/(float)sr);s.filter=(1-a)*noise+a*s.filter;y=x+s.filter*(amount*0.035f);break;}
 case craft::Ingredient::compressor:{const float attack=std::exp(-1.0f/(0.008f*(float)sr)),release=std::exp(-1.0f/(0.12f*(float)sr)),level=std::abs(x);s.envelope=level>s.envelope?attack*s.envelope+(1-attack)*level:release*s.envelope+(1-release)*level;const float threshold=juce::jmap(amount,0.8f,0.12f),ratio=juce::jmap(tone,1.5f,8.0f),db=juce::Decibels::gainToDecibels(s.envelope+1e-9f),over=db-juce::Decibels::gainToDecibels(threshold),reduction=over>0?over*(1-1/ratio):0;y=x*juce::Decibels::decibelsToGain(-reduction);break;}
 default:break;
 }
 x=dry+(y-dry)*moduleMix;if(!std::isfinite(x))x=0;
}
void CraftEngine::process(juce::AudioBuffer<float>& b) noexcept{
 const int n=b.getNumSamples(),channels=juce::jmin(2,b.getNumChannels());const float tw=wet.load(std::memory_order_relaxed),to=output.load(std::memory_order_relaxed),tb=bypass.load(std::memory_order_relaxed)?1.0f:0.0f,smooth=1.0f-std::exp(-1.0f/(0.010f*(float)sr));
 ModuleParams local[maxSlots];for(int k=0;k<maxSlots;++k){local[k].amount=params[(size_t)k][0].load();local[k].rate=params[(size_t)k][1].load();local[k].tone=params[(size_t)k][2].load();local[k].feedback=params[(size_t)k][3].load();local[k].mix=params[(size_t)k][4].load();local[k].enabled=params[(size_t)k][5].load()>0.5f;}
 for(int i=0;i<n;++i){smoothedWet+=(tw-smoothedWet)*smooth;smoothedOutput+=(to-smoothedOutput)*smooth;smoothedBypass+=(tb-smoothedBypass)*smooth;
  for(int c=0;c<channels;++c){float* data=b.getWritePointer(c);const float dry=data[i];float v=dry;for(int k=0;k<maxSlots;++k){const int id=chain[(size_t)k].load(std::memory_order_relaxed);if(local[k].enabled&&id>0&&id<=9)processModule(v,states[(size_t)c][(size_t)k],(craft::Ingredient)id,local[k]);}float effected=(dry+(v-dry)*smoothedWet)*smoothedOutput;const float peak=std::abs(effected),target=peak>0.98f?0.98f/peak:1.0f;auto& limiter=limiterGain[(size_t)c];if(target<limiter)limiter=target;else limiter+=(target-limiter)*(1.0f-std::exp(-1.0f/(0.050f*(float)sr)));effected*=limiter;data[i]=effected*(1-smoothedBypass)+dry*smoothedBypass;}
 }
}
