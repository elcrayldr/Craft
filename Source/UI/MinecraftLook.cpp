#include "MinecraftLook.h"
bool MinecraftLook::loadFrom(const juce::File& root){
 auto gui=root.getChildFile("assets/minecraft/textures/gui/container");
 auto f=gui.getChildFile("crafting_table.png");if(f.existsAsFile())crafting=juce::ImageFileFormat::loadFrom(f);
 f=gui.getChildFile("inventory.png");if(f.existsAsFile())inventory=juce::ImageFileFormat::loadFrom(f);
 f=root.getChildFile("assets/minecraft/textures/gui/widgets.png");if(f.existsAsFile())slot=juce::ImageFileFormat::loadFrom(f);
 return crafting.isValid();
}
void MinecraftLook::drawWorkbench(juce::Graphics&g,juce::Rectangle<float>r)const{
 if(crafting.isValid()){g.setImageResamplingQuality(juce::Graphics::ResamplingQuality::low);g.drawImageWithin(crafting,(int)r.getX(),(int)r.getY(),(int)r.getWidth(),(int)r.getHeight(),juce::RectanglePlacement::centred);return;}
 g.setColour(juce::Colour(0xffc6c6c6));g.fillRect(r);g.setColour(juce::Colour(0xff373737));g.drawRect(r,3.0f);
 g.setColour(juce::Colour(0xffeeeeee));g.drawLine(r.getX()+2,r.getY()+2,r.getRight()-2,r.getY()+2,3);
}
void MinecraftLook::drawSlot(juce::Graphics&g,juce::Rectangle<float>r,bool selected)const{
 g.setColour(juce::Colour(0xff373737));g.fillRect(r);g.setColour(juce::Colour(0xff8b8b8b));g.fillRect(r.reduced(2));g.setColour(juce::Colour(0xff555555));g.fillRect(r.reduced(4));
 if(selected){g.setColour(juce::Colours::white);g.drawRect(r,2.0f);}
}
