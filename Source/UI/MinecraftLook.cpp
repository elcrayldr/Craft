#include "MinecraftLook.h"
#include "MinecraftEmbeddedAssets.h"

bool MinecraftLook::loadFrom(const juce::File& root) {
 auto decode=[](const char* encoded) {
  juce::MemoryOutputStream stream;
  if(juce::Base64::convertFromBase64(stream,encoded))
   return juce::ImageFileFormat::loadFrom(stream.getData(),stream.getDataSize());
  return juce::Image();
 };
 crafting=decode(craft_minecraft_assets::crafting_table);
 if(crafting.isValid()&&crafting.getWidth()>=176&&crafting.getHeight()>=166)
  crafting=crafting.getClippedImage({0,0,176,166});
 if(crafting.isValid()) slot=crafting.getClippedImage({30,17,18,18});
 items[1]=decode(craft_minecraft_assets::amethyst_shard);
 items[2]=decode(craft_minecraft_assets::redstone);
 items[3]=decode(craft_minecraft_assets::ender_pearl);
 items[4]=decode(craft_minecraft_assets::clock_00);
 items[5]=decode(craft_minecraft_assets::echo_shard);
 items[6]=decode(craft_minecraft_assets::blaze_powder);
 items[7]=decode(craft_minecraft_assets::glowstone_dust);
 items[8]=decode(craft_minecraft_assets::gunpowder);
 items[9]=decode(craft_minecraft_assets::repeater);
 oakLeaves=decode(craft_minecraft_assets::oak_leaves);
 oakLog=decode(craft_minecraft_assets::oak_log);
 grassSide=decode(craft_minecraft_assets::grass_block_side);
 shortGrass=decode(craft_minecraft_assets::short_grass);

 if(root.isDirectory()) {
  auto gui=root.getChildFile("assets/minecraft/textures/gui/container/crafting_table.png");
  if(gui.existsAsFile()) {
   auto image=juce::ImageFileFormat::loadFrom(gui);
   if(image.isValid()) {
    if(image.getWidth()>=176&&image.getHeight()>=166)
     image=image.getClippedImage({0,0,176,166});
    crafting=image; slot=crafting.getClippedImage({30,17,18,18});
   }
  }
  const char* names[10]={"","amethyst_shard","redstone","ender_pearl","clock_00","echo_shard","blaze_powder","glowstone_dust","gunpowder","repeater"};
  for(int i=1;i<=9;++i) {
   auto f=root.getChildFile("assets/minecraft/textures/item").getChildFile(juce::String(names[i])+".png");
   if(f.existsAsFile()) {
    auto image=juce::ImageFileFormat::loadFrom(f);
    if(image.isValid()) items[(size_t)i]=image;
   }
  }
  auto blockDir=root.getChildFile("assets/minecraft/textures/block");
  auto loadBlock=[&](const juce::String& name) {
   auto f=blockDir.getChildFile(name+".png");
   return f.existsAsFile()?juce::ImageFileFormat::loadFrom(f):juce::Image();
  };
  auto leaves=loadBlock("oak_leaves"); if(leaves.isValid()) oakLeaves=leaves;
  auto log=loadBlock("oak_log"); if(log.isValid()) oakLog=log;
  auto grass=loadBlock("grass_block_side"); if(grass.isValid()) grassSide=grass;
  auto tuft=loadBlock("short_grass"); if(tuft.isValid()) shortGrass=tuft;
 }
 return crafting.isValid();
}

bool MinecraftLook::hasOriginalItems()const {
 for(int i=1;i<=9;++i) if(!items[(size_t)i].isValid()) return false;
 return true;
}

void MinecraftLook::drawWorkbench(juce::Graphics& g,juce::Rectangle<float> r)const {
 if(crafting.isValid()) {
  g.setImageResamplingQuality(juce::Graphics::lowResamplingQuality);
  g.drawImageWithin(crafting,(int)r.getX(),(int)r.getY(),(int)r.getWidth(),(int)r.getHeight(),juce::RectanglePlacement::stretchToFit);
  return;
 }
 g.setColour(juce::Colour(0xffc6c6c6)); g.fillRect(r);
 g.setColour(juce::Colour(0xff373737)); g.drawRect(r,3.0f);
 g.setColour(juce::Colour(0xffeeeeee)); g.drawLine(r.getX()+2,r.getY()+2,r.getRight()-2,r.getY()+2,3);
}

void MinecraftLook::drawSlot(juce::Graphics& g,juce::Rectangle<float> r,bool selected)const {
 if(slot.isValid()) {
  g.setImageResamplingQuality(juce::Graphics::lowResamplingQuality);
  g.drawImageWithin(slot,(int)r.getX(),(int)r.getY(),(int)r.getWidth(),(int)r.getHeight(),juce::RectanglePlacement::centred);
 } else {
  g.setColour(juce::Colour(0xff373737)); g.fillRect(r);
  g.setColour(juce::Colour(0xff8b8b8b)); g.fillRect(r.reduced(2));
  g.setColour(juce::Colour(0xff555555)); g.fillRect(r.reduced(4));
 }
 if(selected) { g.setColour(juce::Colours::white); g.drawRect(r,2.0f); }
}

void MinecraftLook::drawIngredientIcon(juce::Graphics& g,juce::Rectangle<float> r,craft::Ingredient ingredient)const {
 const int id=(int)ingredient;
 if(id>0&&id<10&&items[(size_t)id].isValid()) {
  g.setImageResamplingQuality(juce::Graphics::lowResamplingQuality);
  g.drawImageWithin(items[(size_t)id],(int)r.getX(),(int)r.getY(),(int)r.getWidth(),(int)r.getHeight(),juce::RectanglePlacement::centred);
  return;
 }
 g.setColour(juce::Colour(0xffd5c48b));
 g.setFont(juce::Font(juce::jmin(13.0f,r.getHeight()*0.22f),juce::Font::bold));
 g.drawFittedText(craft::ingredientName(ingredient),r.toNearestInt(),juce::Justification::centred,2);
}

void MinecraftLook::drawIdleLandscape(juce::Graphics& g,juce::Rectangle<float> area,float phase)const {
 const float x=area.getX(), y=area.getY(), w=area.getWidth(), h=area.getHeight();
 const float ground=y+h*0.68f;
 g.setColour(juce::Colour(0xff79b9e8)); g.fillRect(area);
 // Subtle Minecraft-style sky bands.
 g.setColour(juce::Colour(0xff8bc8ee).withAlpha(0.35f)); g.fillRect(x,y,w,h*0.30f);
 g.setColour(juce::Colour(0xffffeaa0)); g.fillRect(x+w*0.78f,y+h*0.105f,42.0f,42.0f);
 g.setColour(juce::Colour(0xfffff4c8).withAlpha(0.25f)); g.fillRect(x+w*0.78f-8.0f,y+h*0.105f-8.0f,58.0f,58.0f);

 auto cloud=[&](float cx,float cy,float s) {
  const auto white=juce::Colour(0xfff2f7f8);
  g.setColour(juce::Colour(0xffd5e5eb)); g.fillRect(cx+5*s,cy+9*s,54*s,12*s);
  g.setColour(white);
  g.fillRect(cx+13*s,cy+2*s,25*s,12*s);
  g.fillRect(cx+29*s,cy-4*s,24*s,18*s);
  g.fillRect(cx+45*s,cy+4*s,22*s,10*s);
  g.fillRect(cx,cy+9*s,68*s,9*s);
 };
 const float cloudTravel=std::fmod(phase*8.0f,w+220.0f);
 cloud(x+std::fmod(cloudTravel+55.0f,w+220.0f)-100.0f,y+h*0.16f,1.0f);
 cloud(x+std::fmod(cloudTravel+360.0f,w+260.0f)-120.0f,y+h*0.29f,0.72f);
 cloud(x+std::fmod(cloudTravel+720.0f,w+240.0f)-110.0f,y+h*0.10f,0.85f);

 // Distant blocky hills and tree line.
 g.setColour(juce::Colour(0xff8eaaa0));
 g.fillRect(x,ground-86.0f,w,38.0f);
 g.fillRect(x+w*0.08f,ground-112.0f,w*0.16f,26.0f);
 g.fillRect(x+w*0.27f,ground-128.0f,w*0.18f,42.0f);
 g.fillRect(x+w*0.57f,ground-112.0f,w*0.17f,26.0f);
 g.fillRect(x+w*0.77f,ground-136.0f,w*0.15f,50.0f);
 g.setColour(juce::Colour(0xff759b83));
 g.fillRect(x,ground-48.0f,w,48.0f);
 g.fillRect(x+w*0.02f,ground-66.0f,w*0.23f,18.0f);
 g.fillRect(x+w*0.36f,ground-61.0f,w*0.27f,13.0f);
 g.fillRect(x+w*0.70f,ground-70.0f,w*0.25f,22.0f);

 auto tile=[&](const juce::Image& image,float tx,float ty,float tw,float th,juce::Colour fallback) {
  if(image.isValid()) {
   g.setImageResamplingQuality(juce::Graphics::lowResamplingQuality);
   g.drawImageWithin(image,(int)tx,(int)ty,(int)tw,(int)th,juce::RectanglePlacement::stretchToFit);
  } else {
   g.setColour(fallback); g.fillRect(tx,ty,tw,th);
   g.setColour(fallback.darker(0.16f)); g.fillRect(tx+tw*0.55f,ty+th*0.55f,tw*0.45f,th*0.45f);
  }
 };
 auto tree=[&](float tx,float base,float scale,float seed) {
  const float sway=std::sin(phase*1.35f+seed)*2.4f*scale;
  const float trunkW=15.0f*scale, trunkH=78.0f*scale;
  tile(oakLog,tx+25.0f*scale,base-trunkH,trunkW,trunkH,juce::Colour(0xff79502e));
  // Offset each foliage tier by a few pixels: slow leaf-canopy sway.
  tile(oakLeaves,tx+sway,base-112.0f*scale,42.0f*scale,38.0f*scale,juce::Colour(0xff286b32));
  tile(oakLeaves,tx+22.0f*scale+sway*0.7f,base-132.0f*scale,45.0f*scale,42.0f*scale,juce::Colour(0xff347d37));
  tile(oakLeaves,tx+43.0f*scale+sway*0.45f,base-108.0f*scale,37.0f*scale,38.0f*scale,juce::Colour(0xff286b32));
  tile(oakLeaves,tx+12.0f*scale+sway*0.35f,base-88.0f*scale,50.0f*scale,30.0f*scale,juce::Colour(0xff347d37));
 };
 tree(x+w*0.04f,ground+4.0f,0.78f,0.4f);
 tree(x+w*0.20f,ground+2.0f,0.60f,1.8f);
 tree(x+w*0.71f,ground+3.0f,0.68f,2.9f);
 tree(x+w*0.89f,ground+4.0f,0.88f,4.2f);

 // Grass-and-dirt foreground made from repeating 16px block textures.
 for(float tx=x;tx<x+w;tx+=32.0f) {
  tile(grassSide,tx,ground,32.0f,32.0f,juce::Colour(0xff559b35));
  tile(grassSide,tx,ground+32.0f,32.0f,32.0f,juce::Colour(0xff805333));
 }
 g.setColour(juce::Colour(0xff3d762b)); g.fillRect(x,ground+64.0f,w,h-(ground-y)-64.0f);
 // Foreground grass tufts gently move with the breeze.
 for(int i=0;i<18;++i) {
  const float gx=x+std::fmod((float)i*83.0f+phase*5.0f,w+30.0f);
  const float gy=ground-4.0f-(float)((i*17)%11);
  const float lean=std::sin(phase*1.8f+(float)i)*2.0f;
  if(shortGrass.isValid()) {
   g.setImageResamplingQuality(juce::Graphics::lowResamplingQuality);
   g.drawImageWithin(shortGrass,(int)(gx+lean),(int)(gy-18.0f),14,20,juce::RectanglePlacement::centred);
  } else {
   g.setColour(juce::Colour(0xff3d8b32));
   g.fillRect(gx+lean,gy-14.0f,3.0f,14.0f);
   g.fillRect(gx+lean-4.0f,gy-10.0f,5.0f,3.0f);
  }
 }
 // Small pixel details in the air keep the idle scene alive without drawing attention.
 for(int i=0;i<7;++i) {
  const float px=x+std::fmod((float)i*137.0f+phase*13.0f,w);
  const float py=y+h*(0.39f+(float)((i*7)%13)*0.012f)+std::sin(phase*1.5f+i)*3.0f;
  g.setColour(juce::Colour(0xfff4e9a7).withAlpha(0.7f));
  g.fillRect((int)px,(int)py,2,2);
 }
}
