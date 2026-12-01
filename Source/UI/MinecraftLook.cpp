#include "MinecraftLook.h"
#include "MinecraftEmbeddedAssets.h"
bool MinecraftLook::loadFrom(const juce::File& root){
 auto decode=[](const char* encoded){juce::MemoryOutputStream stream;if(juce::Base64::convertFromBase64(stream,encoded))return juce::ImageFileFormat::loadFrom(stream.getData(),stream.getDataSize());return juce::Image();};
 crafting=decode(craft_minecraft_assets::crafting_table);
 if(crafting.isValid()&&crafting.getWidth()>=176&&crafting.getHeight()>=166)crafting=crafting.getClippedImage({0,0,176,166});
 if(crafting.isValid())slot=crafting.getClippedImage({30,17,18,18});
 items[1]=decode(craft_minecraft_assets::amethyst_shard);
 items[2]=decode(craft_minecraft_assets::redstone);
 items[3]=decode(craft_minecraft_assets::ender_pearl);
 items[4]=decode(craft_minecraft_assets::clock_00);
 items[5]=decode(craft_minecraft_assets::echo_shard);
 items[6]=decode(craft_minecraft_assets::blaze_powder);
 items[7]=decode(craft_minecraft_assets::glowstone_dust);
 items[8]=decode(craft_minecraft_assets::gunpowder);
 items[9]=decode(craft_minecraft_assets::repeater);
 // If a full local asset checkout is present, prefer its exact files.
 if(root.isDirectory()){
  auto gui=root.getChildFile("assets/minecraft/textures/gui/container/crafting_table.png");
  if(gui.existsAsFile()){auto image=juce::ImageFileFormat::loadFrom(gui);if(image.isValid()){if(image.getWidth()>=176&&image.getHeight()>=166)image=image.getClippedImage({0,0,176,166});crafting=image;slot=crafting.getClippedImage({30,17,18,18});}}
  const char* names[10]={"","amethyst_shard","redstone","ender_pearl","clock_00","echo_shard","blaze_powder","glowstone_dust","gunpowder","repeater"};
  for(int i=1;i<=9;++i){auto f=root.getChildFile("assets/minecraft/textures/item").getChildFile(juce::String(names[i])+".png");if(f.existsAsFile()){auto image=juce::ImageFileFormat::loadFrom(f);if(image.isValid())items[(size_t)i]=image;}}
 }
 return crafting.isValid();
}
bool MinecraftLook::hasOriginalItems()const{for(int i=1;i<=9;++i)if(!items[(size_t)i].isValid())return false;return true;}
void MinecraftLook::drawWorkbench(juce::Graphics&g,juce::Rectangle<float>r)const{
 if(crafting.isValid()){g.setImageResamplingQuality(juce::Graphics::lowResamplingQuality);g.drawImageWithin(crafting,(int)r.getX(),(int)r.getY(),(int)r.getWidth(),(int)r.getHeight(),juce::RectanglePlacement::stretchToFit);return;}
 g.setColour(juce::Colour(0xffc6c6c6));g.fillRect(r);g.setColour(juce::Colour(0xff373737));g.drawRect(r,3.0f);
 g.setColour(juce::Colour(0xffeeeeee));g.drawLine(r.getX()+2,r.getY()+2,r.getRight()-2,r.getY()+2,3);
}
void MinecraftLook::drawSlot(juce::Graphics&g,juce::Rectangle<float>r,bool selected)const{
 if(slot.isValid()){g.setImageResamplingQuality(juce::Graphics::lowResamplingQuality);g.drawImageWithin(slot,(int)r.getX(),(int)r.getY(),(int)r.getWidth(),(int)r.getHeight(),juce::RectanglePlacement::centred);}
 else{g.setColour(juce::Colour(0xff373737));g.fillRect(r);g.setColour(juce::Colour(0xff8b8b8b));g.fillRect(r.reduced(2));g.setColour(juce::Colour(0xff555555));g.fillRect(r.reduced(4));}
 if(selected){g.setColour(juce::Colours::white);g.drawRect(r,2.0f);}
}
void MinecraftLook::drawIngredientIcon(juce::Graphics&g,juce::Rectangle<float>r,craft::Ingredient ingredient)const{
 const int id=(int)ingredient;if(id>0&&id<10&&items[(size_t)id].isValid()){g.setImageResamplingQuality(juce::Graphics::lowResamplingQuality);g.drawImageWithin(items[(size_t)id],(int)r.getX(),(int)r.getY(),(int)r.getWidth(),(int)r.getHeight(),juce::RectanglePlacement::centred);return;}
 g.setColour(juce::Colour(0xffd5c48b));g.setFont(juce::Font(juce::jmin(13.0f,r.getHeight()*0.22f),juce::Font::bold));g.drawFittedText(craft::ingredientName(ingredient),r.toNearestInt(),juce::Justification::centred,2);
}
