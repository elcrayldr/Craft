#include "PluginEditor.h"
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
 help.setText("DRAG INGREDIENTS INTO THE CRAFTING TABLE  |  ANY SLOT WORKS  |  DUPLICATES ALLOWED",juce::dontSendNotification);help.setColour(juce::Label::textColourId,juce::Colours::white);help.setJustificationType(juce::Justification::centred);addAndMakeVisible(help);
 for(auto*b:{&craftButton,&clearButton,&playButton,&editButton,&bypassButton})addAndMakeVisible(*b);
 craftButton.onClick=[this]{processor.applyRecipe();bypassAttachment=std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(processor.apvts,"bypass",bypassButton);meterLabel.setColour(juce::Label::textColourId,juce::Colours::white);meterLabel.setJustificationType(juce::Justification::centredLeft);addAndMakeVisible(meterLabel);recipe.setText(processor.getRecipeName(),juce::dontSendNotification);startTimerHz(20);repaint();};
 clearButton.onClick=[this]{processor.clearGrid();recipe.setText(processor.getRecipeName(),juce::dontSendNotification);repaint();};
 playButton.onClick=[this]{editMode=false;repaint();};editButton.onClick=[this]{editMode=true;repaint();};
 wet.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);wet.setTextBoxStyle(juce::Slider::TextBoxBelow,false,64,18);wet.setRange(0,1,0.01);wet.setValue(1);addAndMakeVisible(wet);
 output.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);output.setTextBoxStyle(juce::Slider::TextBoxBelow,false,64,18);output.setRange(-24,12,0.1);output.setValue(0);addAndMakeVisible(output);
 wetLabel.setText("WET",juce::dontSendNotification);outLabel.setText("OUTPUT dB",juce::dontSendNotification);addAndMakeVisible(wetLabel);addAndMakeVisible(outLabel);
 wetAttachment=std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(processor.apvts,"wet",wet);outputAttachment=std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(processor.apvts,"output",output);
 recipe.setText(processor.getRecipeName(),juce::dontSendNotification);
}
void CrayLdrCraftAudioProcessorEditor::drawIngredient(juce::Graphics&g,juce::Rectangle<float>r,craft::Ingredient i,bool dragged){
 g.setColour(juce::Colour(0xff292929));g.fillRect(r);g.setColour(juce::Colour(0xff777777));g.drawRect(r,2);
 g.setColour(juce::Colour(0xffd5c48b));g.setFont(juce::Font(juce::jmin(13.0f,r.getHeight()*0.22f),juce::Font::bold));g.drawFittedText(craft::ingredientName(i),r.toNearestInt().reduced(3),juce::Justification::centred,2);
 if(dragged){g.setColour(juce::Colours::white.withAlpha(0.35f));g.fillRect(r);}
}
void CrayLdrCraftAudioProcessorEditor::paint(juce::Graphics&g){
 g.fillAll(juce::Colour(0xff171717));g.setColour(juce::Colour(0xff5b432b));g.fillRect(0,0,getWidth(),58);g.setColour(juce::Colour(0xffa77b4c));g.drawRect(getLocalBounds().toFloat().reduced(3),4);
 auto work=juce::Rectangle<float>(35,88,juce::jmin(650.0f,(float)getWidth()*0.62f),390.0f);look.drawWorkbench(g,work);
 g.setColour(juce::Colour(0xff2a2119));g.fillRect(35,490,getWidth()-70,190);
 g.setColour(juce::Colours::white);g.setFont(15.0f);g.drawText(editMode?"EDIT CRAFT  /  CHAIN":"CRAFTING TABLE",52,68,280,22,juce::Justification::left);
 auto grid=processor.getSlots();
 for(int i=0;i<9;++i){look.drawSlot(g,cells[(size_t)i].toFloat(),hoverCell==i);auto v=grid[(size_t)i];if(v!=craft::Ingredient::none)drawIngredient(g,cells[(size_t)i].toFloat().reduced(7),v);}
 auto result=juce::Rectangle<float>((float)getWidth()-185,220,82,82);look.drawSlot(g,result);
 g.setColour(juce::Colours::white);g.drawText("RESULT",getWidth()-220,190,150,22,juce::Justification::centred);
 auto name=craft::recipeFor(grid);g.setColour(juce::Colour(0xfff0d99b));g.setFont(16.0f);g.drawFittedText(name,juce::Rectangle<int>(getWidth()-255,310,220,52),juce::Justification::centred,2);
 g.setColour(juce::Colours::white);g.drawText("INVENTORY  /  EFFECT INGREDIENTS",52,getHeight()-224,getWidth()-100,24,juce::Justification::left);
 for(int i=0;i<9;++i)drawIngredient(g,inventoryCells[(size_t)i].toFloat(),(craft::Ingredient)(i+1),dragIngredient==i+1);
 if(dragIngredient>0){auto pos=getMouseXYRelative();drawIngredient(g,juce::Rectangle<float>((float)pos.x-45,(float)pos.y-20,90,40),(craft::Ingredient)dragIngredient,true);}
}
void CrayLdrCraftAudioProcessorEditor::resized(){
 const int w=getWidth(),h=getHeight();title.setBounds(20,8,w-40,42);craftButton.setBounds(w-330,92,100,30);clearButton.setBounds(w-220,92,85,30);bypassButton.setBounds(w-125,92,85,30);
 playButton.setBounds(48,h-54,86,28);editButton.setBounds(142,h-54,116,28);wet.setBounds(w-230,h-158,88,92);output.setBounds(w-128,h-158,88,92);wetLabel.setBounds(w-230,h-66,88,18);outLabel.setBounds(w-128,h-66,88,18);recipe.setBounds(w-260,370,230,54);help.setBounds(270,h-54,w-650,28);meterLabel.setBounds(270,h-84,w-650,22);
 const int gx=160,gy=140,cell=juce::jlimit(48,72,(w-520)/8);
 for(int i=0;i<9;++i)cells[(size_t)i]={gx+(i%3)*(cell+7),gy+(i/3)*(cell+7),cell,cell};
 const int ix=52,iy=h-185,iw=juce::jmax(300,w-430),cols=5,gap=8,cw=(iw-gap*(cols-1))/cols,ch=40;
 for(int i=0;i<9;++i){int row=i/cols,col=i%cols;inventoryCells[(size_t)i]={ix+col*(cw+gap),iy+row*(ch+6),cw,ch};}
}
void CrayLdrCraftAudioProcessorEditor::timerCallback(){auto in=juce::Decibels::gainToDecibels(processor.getInputPeak(),-100.0f);auto out=juce::Decibels::gainToDecibels(processor.getOutputPeak(),-100.0f);meterLabel.setText("IN  "+juce::String(in,1)+" dBFS     OUT  "+juce::String(out,1)+" dBFS",juce::dontSendNotification);}
void CrayLdrCraftAudioProcessorEditor::mouseDown(const juce::MouseEvent&e){auto p=e.getPosition();for(int i=0;i<9;++i){if(inventoryCells[(size_t)i].contains(p)){dragIngredient=i+1;repaint();return;}if(cells[(size_t)i].contains(p)){dragIngredient=-i-1;return;}}}
void CrayLdrCraftAudioProcessorEditor::mouseDrag(const juce::MouseEvent&){repaint();}
void CrayLdrCraftAudioProcessorEditor::mouseUp(const juce::MouseEvent&e){
 auto p=e.getPosition();if(dragIngredient>0){for(int i=0;i<9;++i)if(cells[(size_t)i].contains(p)){processor.setSlot(i,(craft::Ingredient)dragIngredient);break;}}
 else if(dragIngredient<0){int i=-dragIngredient-1;if(cells[(size_t)i].contains(p))processor.setSlot(i,craft::Ingredient::none);}
 dragIngredient=0;recipe.setText(processor.getRecipeName(),juce::dontSendNotification);repaint();
}
void CrayLdrCraftAudioProcessorEditor::mouseMove(const juce::MouseEvent&e){int next=-1;for(int i=0;i<9;++i)if(cells[(size_t)i].contains(e.getPosition()))next=i;if(next!=hoverCell){hoverCell=next;repaint();}}
