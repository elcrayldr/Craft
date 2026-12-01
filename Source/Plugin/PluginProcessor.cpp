#include "PluginProcessor.h"
#include "PluginEditor.h"
CrayLdrCraftAudioProcessor::CrayLdrCraftAudioProcessor():AudioProcessor(BusesProperties().withInput("Input",juce::AudioChannelSet::stereo(),true).withOutput("Output",juce::AudioChannelSet::stereo(),true)),apvts(*this,nullptr,"CRAFT_STATE",createParams()){}
juce::AudioProcessorValueTreeState::ParameterLayout CrayLdrCraftAudioProcessor::createParams(){juce::AudioProcessorValueTreeState::ParameterLayout p;p.add(std::make_unique<juce::AudioParameterFloat>("wet","Wet",juce::NormalisableRange<float>(0,1),1));p.add(std::make_unique<juce::AudioParameterFloat>("output","Output",juce::NormalisableRange<float>(-24,12,0.01f),0));for(int i=0;i<9;++i)p.add(std::make_unique<juce::AudioParameterInt>("slot"+juce::String(i),"Craft slot "+juce::String(i),0,9,0));return p;}
void CrayLdrCraftAudioProcessor::prepareToPlay(double sr,int bs){engine.prepare(sr,bs,getTotalNumOutputChannels());applyRecipe();}
bool CrayLdrCraftAudioProcessor::isBusesLayoutSupported(const BusesLayout& l)const{auto in=l.getMainInputChannelSet(),out=l.getMainOutputChannelSet();return in==out&&(out==juce::AudioChannelSet::mono()||out==juce::AudioChannelSet::stereo());}
void CrayLdrCraftAudioProcessor::processBlock(juce::AudioBuffer<float>& b,juce::MidiBuffer&){juce::ScopedNoDenormals no;engine.setChain(getSlots());engine.setWet(apvts.getRawParameterValue("wet")->load());engine.setOutput(juce::Decibels::decibelsToGain(apvts.getRawParameterValue("output")->load()));engine.process(b);}
std::array<craft::Ingredient,9> CrayLdrCraftAudioProcessor::getSlots()const{std::array<craft::Ingredient,9>s{};for(int i=0;i<9;++i)s[(size_t)i]=(craft::Ingredient)(int)apvts.getRawParameterValue("slot"+juce::String(i))->load();return s;}
void CrayLdrCraftAudioProcessor::setSlot(int i,craft::Ingredient v){if(i<0||i>8)return;if(auto*p=apvts.getParameter("slot"+juce::String(i)))p->setValueNotifyingHost(p->convertTo0to1((float)(int)v));applyRecipe();}
void CrayLdrCraftAudioProcessor::clearGrid(){for(int i=0;i<9;++i)setSlot(i,craft::Ingredient::none);}
void CrayLdrCraftAudioProcessor::applyRecipe(){engine.setChain(getSlots());}
void CrayLdrCraftAudioProcessor::getStateInformation(juce::MemoryBlock& d){auto s=apvts.copyState();std::unique_ptr<juce::XmlElement>x(s.createXml());copyXmlToBinary(*x,d);}
void CrayLdrCraftAudioProcessor::setStateInformation(const void* data,int size){std::unique_ptr<juce::XmlElement>x(getXmlFromBinary(data,size));if(x&&x->hasTagName(apvts.state.getType()))apvts.replaceState(juce::ValueTree::fromXml(*x));applyRecipe();}
juce::AudioProcessorEditor* CrayLdrCraftAudioProcessor::createEditor(){return new CrayLdrCraftAudioProcessorEditor(*this);}
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter(){return new CrayLdrCraftAudioProcessor();}
