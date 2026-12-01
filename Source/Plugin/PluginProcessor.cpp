#include <algorithm>
#include <cmath>
#include "PluginProcessor.h"
#include "PluginEditor.h"
CrayLdrCraftAudioProcessor::CrayLdrCraftAudioProcessor():AudioProcessor(BusesProperties().withInput("Input",juce::AudioChannelSet::stereo(),true).withOutput("Output",juce::AudioChannelSet::stereo(),true)),apvts(*this,nullptr,"CRAFT_STATE",createParams()){
 wetRaw=apvts.getRawParameterValue("wet");outputRaw=apvts.getRawParameterValue("output");bypassRaw=apvts.getRawParameterValue("bypass");
 const char* names[6]={"amount","rate","tone","feedback","mix","enabled"};
 for(int i=0;i<9;++i){slotRaw[(size_t)i]=apvts.getRawParameterValue("slot"+juce::String(i));for(int k=0;k<6;++k)moduleRaw[(size_t)i][(size_t)k]=apvts.getRawParameterValue(moduleParamId(i,names[k]));}
}
juce::AudioProcessorValueTreeState::ParameterLayout CrayLdrCraftAudioProcessor::createParams(){
 juce::AudioProcessorValueTreeState::ParameterLayout p;
 p.add(std::make_unique<juce::AudioParameterFloat>("wet","Global Wet / Mix",juce::NormalisableRange<float>(0,1),1));
 p.add(std::make_unique<juce::AudioParameterFloat>("output","Output",juce::NormalisableRange<float>(-24,12,0.01f),0));
 p.add(std::make_unique<juce::AudioParameterBool>("bypass","Bypass",false));
 for(int i=0;i<9;++i){
  p.add(std::make_unique<juce::AudioParameterInt>("slot"+juce::String(i),"Craft slot "+juce::String(i),0,9,0));
  const auto prefix="m"+juce::String(i)+"_";
  p.add(std::make_unique<juce::AudioParameterFloat>(prefix+"amount","Module "+juce::String(i+1)+" Amount",juce::NormalisableRange<float>(0,1,0.001f),0.5f));
  p.add(std::make_unique<juce::AudioParameterFloat>(prefix+"rate","Module "+juce::String(i+1)+" Rate",juce::NormalisableRange<float>(0,1,0.001f),0.35f));
  p.add(std::make_unique<juce::AudioParameterFloat>(prefix+"tone","Module "+juce::String(i+1)+" Tone",juce::NormalisableRange<float>(0,1,0.001f),0.75f));
  p.add(std::make_unique<juce::AudioParameterFloat>(prefix+"feedback","Module "+juce::String(i+1)+" Feedback",juce::NormalisableRange<float>(0,0.94f,0.001f),0.3f));
  p.add(std::make_unique<juce::AudioParameterFloat>(prefix+"mix","Module "+juce::String(i+1)+" Mix",juce::NormalisableRange<float>(0,1,0.001f),1.0f));
  p.add(std::make_unique<juce::AudioParameterBool>(prefix+"enabled","Module "+juce::String(i+1)+" Enabled",true));
 }
 return p;
}
void CrayLdrCraftAudioProcessor::prepareToPlay(double sr,int bs){engine.prepare(sr,bs,getTotalNumOutputChannels());publishEngineState();}
bool CrayLdrCraftAudioProcessor::isBusesLayoutSupported(const BusesLayout& l)const{auto in=l.getMainInputChannelSet(),out=l.getMainOutputChannelSet();return in==out&&(out==juce::AudioChannelSet::mono()||out==juce::AudioChannelSet::stereo());}
void CrayLdrCraftAudioProcessor::publishEngineState() noexcept{
 engine.setChain(getSlots());
 for(int i=0;i<9;++i){CraftEngine::ModuleParams p;
  p.amount=moduleRaw[(size_t)i][0]->load(std::memory_order_relaxed);
  p.rate=moduleRaw[(size_t)i][1]->load(std::memory_order_relaxed);
  p.tone=moduleRaw[(size_t)i][2]->load(std::memory_order_relaxed);
  p.feedback=moduleRaw[(size_t)i][3]->load(std::memory_order_relaxed);
  p.mix=moduleRaw[(size_t)i][4]->load(std::memory_order_relaxed);
  p.enabled=moduleRaw[(size_t)i][5]->load(std::memory_order_relaxed)>0.5f;
  engine.setModuleParams(i,p);
 }
}
void CrayLdrCraftAudioProcessor::processBlock(juce::AudioBuffer<float>& b,juce::MidiBuffer&){
 juce::ScopedNoDenormals no;
 float inPeak=0.0f;for(int ch=0;ch<b.getNumChannels();++ch)inPeak=juce::jmax(inPeak,b.getMagnitude(ch,0,b.getNumSamples()));
 inputPeak.store(inPeak,std::memory_order_relaxed);
 publishEngineState();
 engine.setWet(wetRaw->load(std::memory_order_relaxed));
 engine.setOutput(juce::Decibels::decibelsToGain(outputRaw->load(std::memory_order_relaxed)));
 engine.setBypass(bypassRaw->load(std::memory_order_relaxed)>0.5f);
 engine.process(b);
 float outPeak=0.0f;for(int ch=0;ch<b.getNumChannels();++ch)outPeak=juce::jmax(outPeak,b.getMagnitude(ch,0,b.getNumSamples()));
 outputPeak.store(outPeak,std::memory_order_relaxed);
}
std::array<craft::Ingredient,9> CrayLdrCraftAudioProcessor::getSlots()const{
 std::array<craft::Ingredient,9>s{};for(int i=0;i<9;++i)s[(size_t)i]=(craft::Ingredient)(int)slotRaw[(size_t)i]->load(std::memory_order_relaxed);return s;
}
void CrayLdrCraftAudioProcessor::setSlot(int i,craft::Ingredient v){
 if(i<0||i>8)return;
 if(auto*p=apvts.getParameter("slot"+juce::String(i)))p->setValueNotifyingHost(p->convertTo0to1((float)(int)v));
 if(v!=craft::Ingredient::none){
  float amount=0.5f,rate=0.35f,tone=0.75f,feedback=0.3f;
  switch(v){
   case craft::Ingredient::pitch: amount=0.375f;rate=0.5f;tone=0.75f;break; // -3 semitones
   case craft::Ingredient::filter: amount=0.72f;tone=0.42f;break;
   case craft::Ingredient::reverb: amount=0.62f;rate=0.48f;break;
   case craft::Ingredient::delay: amount=0.42f;rate=0.12f;feedback=0.42f;break;
   case craft::Ingredient::chorus: amount=0.55f;rate=0.25f;break;
   case craft::Ingredient::distortion: amount=0.28f;break;
   case craft::Ingredient::saturation: amount=0.32f;break;
   case craft::Ingredient::noise: amount=0.18f;tone=0.62f;break;
   case craft::Ingredient::compressor: amount=0.62f;tone=0.35f;break;
   default:break;
  }
  const char* names[6]={"amount","rate","tone","feedback","mix","enabled"};
  const float values[6]={amount,rate,tone,feedback,1.0f,1.0f};
  for(int k=0;k<6;++k)if(auto*p=apvts.getParameter(moduleParamId(i,names[k])))p->setValueNotifyingHost(p->convertTo0to1(values[k]));
 }
 engine.setChain(getSlots());publishEngineState();
}
void CrayLdrCraftAudioProcessor::clearGrid(){for(int i=0;i<9;++i)setSlot(i,craft::Ingredient::none);}
void CrayLdrCraftAudioProcessor::moveSlot(int from,int to){
 if(from<0||from>8||to<0||to>8||from==to)return;
 auto s=getSlots();auto v=s[(size_t)from];if(from<to)for(int i=from;i<to;++i)s[(size_t)i]=s[(size_t)(i+1)];else for(int i=from;i>to;--i)s[(size_t)i]=s[(size_t)(i-1)];s[(size_t)to]=v;
 const char* names[6]={"amount","rate","tone","feedback","mix","enabled"};
 std::array<std::array<float,6>,9> moduleValues{};
 for(int i=0;i<9;++i)for(int k=0;k<6;++k)moduleValues[(size_t)i][(size_t)k]=apvts.getRawParameterValue(moduleParamId(i,names[k]))->load(std::memory_order_relaxed);
 auto moved=moduleValues[(size_t)from];if(from<to)for(int i=from;i<to;++i)moduleValues[(size_t)i]=moduleValues[(size_t)(i+1)];else for(int i=from;i>to;--i)moduleValues[(size_t)i]=moduleValues[(size_t)(i-1)];moduleValues[(size_t)to]=moved;
 for(int i=0;i<9;++i){
  if(auto*p=apvts.getParameter("slot"+juce::String(i)))p->setValueNotifyingHost(p->convertTo0to1((float)(int)s[(size_t)i]));
  for(int k=0;k<6;++k)if(auto*p=apvts.getParameter(moduleParamId(i,names[k]))){const float value=moduleValues[(size_t)i][(size_t)k];p->setValueNotifyingHost(p->convertTo0to1(value));}
 }
 engine.setChain(s);publishEngineState();
}
void CrayLdrCraftAudioProcessor::swapSlots(int first,int second){
 if(first<0||first>8||second<0||second>8||first==second)return;
 auto slots=getSlots();std::swap(slots[(size_t)first],slots[(size_t)second]);
 const char* names[6]={"amount","rate","tone","feedback","mix","enabled"};
 for(const auto* name:names){auto* a=apvts.getParameter(moduleParamId(first,name));auto* b=apvts.getParameter(moduleParamId(second,name));if(a&&b){const float av=a->getValue(),bv=b->getValue();a->setValueNotifyingHost(bv);b->setValueNotifyingHost(av);}}
 for(int i=0;i<9;++i)if(auto*p=apvts.getParameter("slot"+juce::String(i)))p->setValueNotifyingHost(p->convertTo0to1((float)(int)slots[(size_t)i]));
 engine.setChain(slots);publishEngineState();
}
void CrayLdrCraftAudioProcessor::applyRecipe(){
 auto slots=getSlots();engine.setChain(slots);
 const auto recipe=craft::recipeFor(slots);
 for(int i=0;i<9;++i){
  auto id=slots[(size_t)i];float amount=0.5f,rate=0.35f,tone=0.75f,feedback=0.3f;
  switch(id){
   case craft::Ingredient::pitch:amount=0.375f;rate=0.50f;break;
   case craft::Ingredient::filter:amount=0.72f;tone=0.42f;break;
   case craft::Ingredient::reverb:amount=0.62f;rate=0.48f;break;
   case craft::Ingredient::delay:amount=0.42f;rate=0.34f;feedback=0.42f;break;
   case craft::Ingredient::chorus:amount=0.34f;rate=0.25f;break;
   case craft::Ingredient::distortion:amount=0.28f;break;
   case craft::Ingredient::saturation:amount=0.32f;break;
   case craft::Ingredient::noise:amount=0.18f;tone=0.62f;break;
   case craft::Ingredient::compressor:amount=0.62f;tone=0.35f;break;
   default:break;
  }
  if(recipe=="Echo Chamber"&&id==craft::Ingredient::delay){rate=0.30f;feedback=0.48f;}
  if(recipe=="Echo Chamber"&&id==craft::Ingredient::reverb)amount=0.68f;
  if(recipe=="Slowed + Reverb"&&id==craft::Ingredient::pitch)amount=0.375f;
  if(recipe=="Underwater"&&id==craft::Ingredient::filter)tone=0.12f;
  if(recipe=="Dub Echo"&&id==craft::Ingredient::delay){rate=0.24f;feedback=0.55f;}
  if(recipe=="Lo-Fi"&&id==craft::Ingredient::noise)amount=0.32f;
  if(recipe=="Dream"&&id==craft::Ingredient::pitch)amount=0.2916667f;
  if(recipe=="Shimmer"&&id==craft::Ingredient::pitch)amount=0.7916667f;
  if(recipe=="Wasteland"&&id==craft::Ingredient::distortion)amount=0.72f;
  if(recipe=="Old Radio"&&id==craft::Ingredient::filter)tone=0.18f;
  const float values[6]={amount,rate,tone,feedback,1.0f,1.0f};
  const char* names[6]={"amount","rate","tone","feedback","mix","enabled"};
  for(int k=0;k<6;++k)if(auto*p=apvts.getParameter(moduleParamId(i,names[k])))p->setValueNotifyingHost(p->convertTo0to1(values[k]));
 }
 publishEngineState();
}
void CrayLdrCraftAudioProcessor::getStateInformation(juce::MemoryBlock& d){
 auto s=apvts.copyState();s.setProperty("craftVersion",2,nullptr);
 std::unique_ptr<juce::XmlElement>x(s.createXml());copyXmlToBinary(*x,d);
}
void CrayLdrCraftAudioProcessor::setStateInformation(const void* data,int size){
 std::unique_ptr<juce::XmlElement>x(getXmlFromBinary(data,size));
 if(x&&x->hasTagName(apvts.state.getType())){
  apvts.replaceState(juce::ValueTree::fromXml(*x));
  const int version=(int)apvts.state.getProperty("craftVersion",1);
  if(version<2){
   const auto slots=getSlots();const auto recipe=craft::recipeFor(slots);
   for(int i=0;i<9;++i)if(slots[(size_t)i]==craft::Ingredient::pitch){
    const float oldAmount=moduleRaw[(size_t)i][0]->load(std::memory_order_relaxed);
    float migrated=oldAmount;
    if(recipe=="Slowed + Reverb"&&std::abs(oldAmount-0.25f)<0.001f)migrated=0.375f;
    else if(recipe=="Dream"&&std::abs(oldAmount-0.40f)<0.001f)migrated=0.2916667f;
    else if(recipe=="Shimmer"&&std::abs(oldAmount-0.68f)<0.001f)migrated=0.7916667f;
    else if(std::abs(oldAmount-0.50f)<0.001f)migrated=0.375f;
    if(migrated!=oldAmount)if(auto*p=apvts.getParameter(moduleParamId(i,"amount")))p->setValueNotifyingHost(p->convertTo0to1(migrated));
   }
   apvts.state.setProperty("craftVersion",2,nullptr);
  }
 }
 publishEngineState();
}
juce::AudioProcessorEditor* CrayLdrCraftAudioProcessor::createEditor(){return new CrayLdrCraftAudioProcessorEditor(*this);}
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter(){return new CrayLdrCraftAudioProcessor();}
