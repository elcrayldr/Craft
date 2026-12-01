#include "PluginEditor.h"
#include <array>
CrayLdrCraftAudioProcessorEditor::CrayLdrCraftAudioProcessorEditor(CrayLdrCraftAudioProcessor&p):AudioProcessorEditor(&p),processor(p){
 setSize(1100,760);setResizable(true,true);setResizeLimits(820,620,1600,1100);
 #if defined(CRAFT_MINECRAFT_ASSET_DIR)
 auto root=juce::File(CRAFT_MINECRAFT_ASSET_DIR);
 #else
 auto root=juce::File::getCurrentWorkingDirectory().getChildFile("Resources/MinecraftAssets");
 #endif
 if(!root.isDirectory())root=juce::File::getSpecialLocation(juce::File::currentExecutableFile).getParentDirectory().getChildFile("Resources/MinecraftAssets");
 look.loadFrom(root);
 title.setText("CRAY LDR CRAFT",juce::dontSendNotification);title.setColour(juce::Label::textColourId,juce::Colours::white);title.setJustificationType(juce::Justification::centred);title.setFont(juce::Font(25.0f,juce::Font::bold));addAndMakeVisible(title);
 recipe.setColour(juce::Label::textColourId,juce::Colour(0xfff0d99b));recipe.setJustificationType(juce::Justification::centred);recipe.setFont(juce::Font(17.0f,juce::Font::bold));addAndMakeVisible(recipe);
 help.setColour(juce::Label::textColourId,juce::Colours::white);help.setJustificationType(juce::Justification::centred);addAndMakeVisible(help);
 moduleTitle.setColour(juce::Label::textColourId,juce::Colour(0xfff0d99b));moduleTitle.setJustificationType(juce::Justification::centred);moduleTitle.setFont(juce::Font(15.0f,juce::Font::bold));addAndMakeVisible(moduleTitle);
 for(auto*b:{&craftButton,&clearButton,&playButton,&editButton,&bypassButton,&moveEarlier,&moveLater})addAndMakeVisible(*b);
 addAndMakeVisible(moduleEnabled);
 craftButton.onClick=[this]{processor.applyRecipe();recipe.setText(processor.getRecipeName(),juce::dontSendNotification);repaint();};
 clearButton.onClick=[this]{processor.clearGrid();recipe.setText(processor.getRecipeName(),juce::dontSendNotification);selectedSlot=0;repaint();};
 playButton.onClick=[this]{editMode=false;help.setText("PLAY MODE  |  CRAFT A RECIPE, THEN PROCESS AUDIO THROUGH ITS EFFECT CHAIN",juce::dontSendNotification);resized();repaint();};
 editButton.onClick=[this]{editMode=true;help.setText("EDIT CRAFT  |  SELECT A FILLED SLOT TO EDIT ITS EFFECT PARAMETERS",juce::dontSendNotification);refreshModuleAttachments();resized();repaint();};
 moveEarlier.onClick=[this]{if(selectedSlot>0){processor.moveSlot(selectedSlot,selectedSlot-1);--selectedSlot;refreshModuleAttachments();repaint();}};
 moveLater.onClick=[this]{if(selectedSlot<8){processor.moveSlot(selectedSlot,selectedSlot+1);++selectedSlot;refreshModuleAttachments();repaint();}};
 wet.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);wet.setTextBoxStyle(juce::Slider::TextBoxBelow,false,64,18);wet.setRange(0,1,0.01);addAndMakeVisible(wet);
 output.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);output.setTextBoxStyle(juce::Slider::TextBoxBelow,false,64,18);output.setRange(-24,12,0.1);addAndMakeVisible(output);
 wetLabel.setText("WET",juce::dontSendNotification);outLabel.setText("OUTPUT dB",juce::dontSendNotification);addAndMakeVisible(wetLabel);addAndMakeVisible(outLabel);
 wetAttachment=std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(processor.apvts,"wet",wet);outputAttachment=std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(processor.apvts,"output",output);
 bypassAttachment=std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(processor.apvts,"bypass",bypassButton);
 const char* names[5]={"AMOUNT","RATE","TONE","FEEDBACK","MODULE MIX"};
 for(int i=0;i<5;++i){moduleLabels[(size_t)i].setText(names[i],juce::dontSendNotification);moduleLabels[(size_t)i].setColour(juce::Label::textColourId,juce::Colours::white);moduleLabels[(size_t)i].setJustificationType(juce::Justification::centred);addAndMakeVisible(moduleLabels[(size_t)i]);auto&s=moduleSliders[(size_t)i];s.setSliderStyle(juce::Slider::LinearHorizontal);s.setTextBoxStyle(juce::Slider::TextBoxRight,false,48,18);addAndMakeVisible(s);s.setTooltip(names[i]);}
 meterLabel.setColour(juce::Label::textColourId,juce::Colours::white);meterLabel.setJustificationType(juce::Justification::centredLeft);addAndMakeVisible(meterLabel);
 recipe.setText(processor.getRecipeName(),juce::dontSendNotification);
 help.setText("DRAG EFFECT ITEMS INTO THE CRAFTING GRID  |  ANY SLOT WORKS  |  DUPLICATES ALLOWED",juce::dontSendNotification);
 refreshModuleAttachments();startTimerHz(20);
}
void CrayLdrCraftAudioProcessorEditor::refreshModuleAttachments(){
 for(auto&a:moduleAttachments)a.reset();
 moduleEnabledAttachment.reset();
 moduleEnabledAttachment=std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(processor.apvts,CrayLdrCraftAudioProcessor::moduleParamId(selectedSlot,"enabled"),moduleEnabled);
 for(int i=0;i<5;++i)moduleAttachments[(size_t)i]=std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(processor.apvts,CrayLdrCraftAudioProcessor::moduleParamId(selectedSlot,juce::String(i==0?"amount":i==1?"rate":i==2?"tone":i==3?"feedback":"mix")),moduleSliders[(size_t)i]);
 auto slots=processor.getSlots();auto id=slots[(size_t)selectedSlot];
 moduleTitle.setText("SLOT "+juce::String(selectedSlot+1)+"  /  "+craft::ingredientName(id),juce::dontSendNotification);
}
void CrayLdrCraftAudioProcessorEditor::paint(juce::Graphics&g){
 g.fillAll(juce::Colour(0xff171717));g.setColour(juce::Colour(0xff5b432b));g.fillRect(0,0,getWidth(),58);g.setColour(juce::Colour(0xffa77b4c));g.drawRect(getLocalBounds().toFloat().reduced(3),4);
 const float scale=juce::jmin((float)(getWidth()-520)/176.0f,(float)(getHeight()-300)/166.0f);
 const float tableX=30.0f,tableY=96.0f,tableW=176.0f*scale,tableH=166.0f*scale;
 look.drawWorkbench(g,{tableX,tableY,tableW,tableH});
 auto slots=processor.getSlots();
 for(int i=0;i<9;++i){if(hoverCell==i||selectedSlot==i&&editMode){g.setColour(juce::Colours::white.withAlpha(0.35f));g.fillRect(cells[(size_t)i].toFloat());}auto id=slots[(size_t)i];if(id!=craft::Ingredient::none)look.drawIngredientIcon(g,cells[(size_t)i].toFloat().reduced(8),id);}
 auto result=juce::Rectangle<float>(tableX+124.0f*scale,tableY+35.0f*scale,18.0f*scale,18.0f*scale);
 auto name=craft::recipeFor(slots);if(name=="Echo Chamber")look.drawIngredientIcon(g,result.reduced(3),craft::Ingredient::reverb);else if(name=="Slowed + Reverb")look.drawIngredientIcon(g,result.reduced(3),craft::Ingredient::pitch);else if(name!="Empty recipe")look.drawIngredientIcon(g,result.reduced(3),craft::Ingredient::compressor);
 
 g.setColour(juce::Colours::white);g.setFont(13.0f);g.drawText(editMode?"EDIT CRAFT / MODULE EDITOR":"PLAY MODE / AUDIO EFFECT",620,118,getWidth()-650,22,juce::Justification::centred);
 g.setColour(juce::Colour(0xff30251a));g.fillRoundedRectangle(32.0f,(float)getHeight()-184.0f,(float)getWidth()-64.0f,130.0f,5.0f);
 g.setColour(juce::Colour(0xffc79b61));g.drawRoundedRectangle(32.0f,(float)getHeight()-184.0f,(float)getWidth()-64.0f,130.0f,5.0f,2.0f);
 g.setColour(juce::Colours::white);g.setFont(14.0f);g.drawText("INVENTORY",48,getHeight()-178,180,22,juce::Justification::left);
 for(int i=0;i<9;++i){look.drawSlot(g,inventoryCells[(size_t)i].toFloat());look.drawIngredientIcon(g,inventoryCells[(size_t)i].toFloat().reduced(7),(craft::Ingredient)(i+1));}
 if(dragIngredient>0){auto pos=getMouseXYRelative();look.drawIngredientIcon(g,{(float)pos.x-22,(float)pos.y-22,44,44},(craft::Ingredient)dragIngredient);}
 if(editMode){g.setColour(juce::Colour(0xff30251a));g.fillRoundedRectangle(620.0f,205.0f,(float)getWidth()-650.0f,250.0f,5.0f);g.setColour(juce::Colour(0xffc79b61));g.drawRoundedRectangle(620.0f,205.0f,(float)getWidth()-650.0f,250.0f,5.0f,2.0f);}
}
void CrayLdrCraftAudioProcessorEditor::resized(){
 const int w=getWidth(),h=getHeight();title.setBounds(20,8,w-40,42);
 craftButton.setBounds(w-330,70,95,28);clearButton.setBounds(w-225,70,82,28);bypassButton.setBounds(w-133,70,92,28);
 playButton.setBounds(44,h-42,80,26);editButton.setBounds(132,h-42,110,26);
 help.setBounds(255,h-42,w-520,26);meterLabel.setBounds(620,178,w-650,22);recipe.setBounds(620,142,w-650,32);
 wet.setBounds(w-230,h-158,82,82);output.setBounds(w-130,h-158,82,82);wetLabel.setBounds(w-230,h-74,82,18);outLabel.setBounds(w-130,h-74,82,18);
 const int actionW=juce::jmax(45,(w-650)/3);moveEarlier.setBounds(625,410,actionW,26);moveLater.setBounds(630+actionW,410,actionW,26);moduleEnabled.setBounds(635+2*actionW,410,actionW+5,26);
 moduleTitle.setBounds(630,210,w-670,26);
 const float scale=juce::jmin((float)(w-520)/176.0f,(float)(h-300)/166.0f);
 const int sx=30+(int)(30.0f*scale),sy=96+(int)(17.0f*scale),cell=(int)(18.0f*scale);
 for(int i=0;i<9;++i)cells[(size_t)i]={sx+(i%3)*(cell+(int)scale),sy+(i/3)*(cell+(int)scale),cell,cell};
 const int ix=52,iy=h-154,cellW=44,cellH=44,gap=8;
 for(int i=0;i<9;++i){const int row=i/5,col=i%5;inventoryCells[(size_t)i]={ix+col*(cellW+gap),iy+row*(cellH+gap),cellW,cellH};}
 const int labelW=72,sliderX=630+labelW,sliderW=juce::jmax(40,w-sliderX-24),sliderY=246,rowH=32;
 for(int i=0;i<5;++i){moduleLabels[(size_t)i].setBounds(630,sliderY+i*rowH,labelW,rowH);moduleSliders[(size_t)i].setBounds(sliderX,sliderY+i*rowH,sliderW,rowH);}
 for(int i=0;i<5;++i){moduleSliders[(size_t)i].setVisible(editMode);moduleLabels[(size_t)i].setVisible(editMode);}
 moduleTitle.setVisible(editMode);moveEarlier.setVisible(editMode);moveLater.setVisible(editMode);moduleEnabled.setVisible(editMode);
}
void CrayLdrCraftAudioProcessorEditor::timerCallback(){auto in=juce::Decibels::gainToDecibels(processor.getInputPeak(),-100.0f);auto out=juce::Decibels::gainToDecibels(processor.getOutputPeak(),-100.0f);meterLabel.setText("IN  "+juce::String(in,1)+" dBFS     OUT  "+juce::String(out,1)+" dBFS",juce::dontSendNotification);}
void CrayLdrCraftAudioProcessorEditor::mouseDown(const juce::MouseEvent&e){auto p=e.getPosition();for(int i=0;i<9;++i){if(inventoryCells[(size_t)i].contains(p)){dragIngredient=i+1;repaint();return;}if(cells[(size_t)i].contains(p)){selectedSlot=i;if(processor.getSlots()[(size_t)i]!=craft::Ingredient::none){refreshModuleAttachments();}dragIngredient=-i-1;repaint();return;}}}
void CrayLdrCraftAudioProcessorEditor::mouseDrag(const juce::MouseEvent&){repaint();}
void CrayLdrCraftAudioProcessorEditor::mouseUp(const juce::MouseEvent&e){
 auto p=e.getPosition();
 if(dragIngredient>0){for(int i=0;i<9;++i)if(cells[(size_t)i].contains(p)){processor.setSlot(i,(craft::Ingredient)dragIngredient);selectedSlot=i;refreshModuleAttachments();break;}}
 else if(dragIngredient<0){int source=-dragIngredient-1;bool droppedOnGrid=false;for(int i=0;i<9;++i)if(cells[(size_t)i].contains(p)){droppedOnGrid=true;if(i!=source)processor.swapSlots(source,i);selectedSlot=i;refreshModuleAttachments();break;}if(!droppedOnGrid)processor.setSlot(source,craft::Ingredient::none);}
 dragIngredient=0;recipe.setText(processor.getRecipeName(),juce::dontSendNotification);repaint();
}
void CrayLdrCraftAudioProcessorEditor::mouseMove(const juce::MouseEvent&e){
 int nextCell=-1,nextInventory=-1;
 for(int i=0;i<9;++i){if(cells[(size_t)i].contains(e.getPosition()))nextCell=i;if(inventoryCells[(size_t)i].contains(e.getPosition()))nextInventory=i;}
 if(nextCell!=hoverCell||nextInventory!=hoverInventory){
  hoverCell=nextCell;hoverInventory=nextInventory;
  if(nextCell>=0)help.setText("CRAFTING SLOT "+juce::String(nextCell+1)+"  |  CLICK TO SELECT / DRAG TO MOVE / DRAG OUT TO REMOVE",juce::dontSendNotification);
  else if(nextInventory>=0)help.setText("INGREDIENT: "+craft::ingredientName((craft::Ingredient)(nextInventory+1)),juce::dontSendNotification);
  else help.setText("DRAG EFFECT ITEMS INTO THE CRAFTING GRID  |  ANY SLOT WORKS  |  DUPLICATES ALLOWED",juce::dontSendNotification);
  repaint();
 }
}
