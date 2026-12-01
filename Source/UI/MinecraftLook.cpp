#include "MinecraftLook.h"
bool MinecraftLook::loadFrom(const juce::File& root){
 auto gui=root.getChildFile("assets/minecraft/textures/gui/container");
 auto f=gui.getChildFile("crafting_table.png");if(f.existsAsFile())crafting=juce::ImageFileFormat::loadFrom(f);
 f=gui.getChildFile("inventory.png");if(f.existsAsFile())inventory=juce::ImageFileFormat::loadFrom(f);
 f=root.getChildFile("assets/minecraft/textures/gui/widgets.png");if(f.existsAsFile())slot=juce::ImageFileFormat::loadFrom(f);
 const char* names[10]={"","amethyst_shard","redstone","ender_pearl","clock","echo_shard","blaze_powder","glowstone_dust","gunpowder","piston"};
 for(int i=1;i<=9;++i){auto item=root.getChildFile("assets/minecraft/textures/item").getChildFile(juce::String(names[i])+".png");if(item.existsAsFile())items[(size_t)i]=juce::ImageFileFormat::loadFrom(item);}
 return crafting.isValid();
}
bool MinecraftLook::hasOriginalItems()const{for(int i=1;i<=9;++i)if(!items[(size_t)i].isValid())return false;return true;}
void MinecraftLook::drawWorkbench(juce::Graphics&g,juce::Rectangle<float>r)const{
 if(crafting.isValid()){g.setImageResamplingQuality(juce::Graphics::lowResamplingQuality);g.drawImage(crafting,r);return;}
 g.setColour(juce::Colour(0xffc6c6c6));g.fillRect(r);g.setColour(juce::Colour(0xff373737));g.drawRect(r,3.0f);
 g.setColour(juce::Colour(0xffeeeeee));g.drawLine(r.getX()+2,r.getY()+2,r.getRight()-2,r.getY()+2,3);
}
void MinecraftLook::drawSlot(juce::Graphics&g,juce::Rectangle<float>r,bool selected)const{
 g.setColour(juce::Colour(0xff373737));g.fillRect(r);g.setColour(juce::Colour(0xff8b8b8b));g.fillRect(r.reduced(2));g.setColour(juce::Colour(0xff555555));g.fillRect(r.reduced(4));
 if(selected){g.setColour(juce::Colours::white);g.drawRect(r,2.0f);}
}
void MinecraftLook::drawIngredientIcon(juce::Graphics&g,juce::Rectangle<float>r,craft::Ingredient ingredient)const{
 const int id=(int)ingredient;if(id>0&&id<10&&items[(size_t)id].isValid()){g.setImageResamplingQuality(juce::Graphics::lowResamplingQuality);g.drawImageWithin(items[(size_t)id],(int)r.getX(),(int)r.getY(),(int)r.getWidth(),(int)r.getHeight(),juce::RectanglePlacement::centred);return;}
 g.setColour(juce::Colour(0xffd5c48b));g.setFont(juce::Font(juce::jmin(13.0f,r.getHeight()*0.22f),juce::Font::bold));g.drawFittedText(craft::ingredientName(ingredient),r.toNearestInt(),juce::Justification::centred,2);
}
