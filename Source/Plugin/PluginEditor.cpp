#include "PluginEditor.h"
#include <array>
#include <cmath>
#include <cstring>
#include <vector>
#if JUCE_WINDOWS
 #include <windows.h>
 #include <mmsystem.h>
#endif

namespace {
juce::String ingredientDescription(craft::Ingredient id) {
    switch (id) {
        case craft::Ingredient::pitch: return "Dual-head granular pitch shifter. Range: -12 to +12 semitones. Changes pitch while preserving playback duration; formants are not preserved.";
        case craft::Ingredient::filter: return "One-pole low-pass filter. Tone controls cutoff from approximately 200 Hz to 16 kHz. No resonance control.";
        case craft::Ingredient::reverb: return "Four-comb feedback reverb followed by two diffuser stages. Amount controls the wet reverb energy and decay.";
        case craft::Ingredient::delay: return "Interpolated echo from 60 ms to 1.5 s. Feedback controls repeats; Tone darkens the repeats.";
        case craft::Ingredient::chorus: return "Modulated delay chorus. Rate: 0.08–4.5 Hz; depth: 2–18 ms. Adds movement and stereo modulation.";
        case craft::Ingredient::distortion: return "Harder tanh waveshaping with 1x–18x drive. Adds strong upper harmonics and clipping.";
        case craft::Ingredient::saturation: return "Softer tanh saturation with 1x–7x drive and additional soft limiting.";
        case craft::Ingredient::noise: return "Adds filtered pseudo-white noise, mixed at up to 10% of signal amplitude.";
        case craft::Ingredient::compressor: return "Peak-envelope compressor. Fixed 8 ms attack / 120 ms release; threshold and ratio vary with Amount and Tone.";
        default: return "Select an ingredient to inspect its processing behaviour.";
    }
}
juce::String recipeDescription(const juce::String& name) {
    if(name=="Echo Chamber") return "Delay + Reverb: approximately 492 ms echo time, moderate feedback and a dense four-comb reverb tail.";
    if(name=="Slowed + Reverb") return "Pitch down 3 semitones (-300 cents) with reverb. Pitch changes; playback duration is preserved.";
    if(name=="Underwater") return "Low-pass filtering at roughly 310 Hz followed by reverb, creating a heavily darkened, submerged tone.";
    if(name=="Dub Echo") return "Filtered delay with approximately 406 ms spacing and stronger feedback for dub-style repeats.";
    if(name=="Lo-Fi") return "Soft saturation combined with a filtered noise layer for controlled lo-fi texture.";
    if(name=="Dream") return "Pitch down 5 semitones (-500 cents) combined with delay for a darker, drifting echo.";
    if(name=="Shimmer") return "Pitch up 7 semitones (+700 cents) with chorus modulation for a brighter, wider texture.";
    if(name=="Wasteland") return "Aggressive distortion combined with a filtered noise layer.";
    if(name=="Old Radio") return "Low-pass filtering around 390 Hz combined with distortion for a narrow, rough radio tone.";
    if(name=="Empty recipe") return "Place ingredients in the 3x3 grid or open RECIPES to choose a prepared combination.";
    if(name.startsWith("Custom mix")) return "Custom chain. Effects are processed in grid order, from top-left to bottom-right.";
    return ingredientDescription(craft::Ingredient::none);
}
#if JUCE_WINDOWS
void put16(std::vector<char>& b, size_t p, uint16_t v) {
    b[p] = (char)(v & 255); b[p+1] = (char)((v >> 8) & 255);
}
void put32(std::vector<char>& b, size_t p, uint32_t v) {
    for (int i=0;i<4;++i) b[p+(size_t)i] = (char)((v >> (8*i)) & 255);
}
std::vector<char> makeUiTone(float startHz, float endHz, float seconds) {
    constexpr uint32_t sampleRate=22050;
    const auto count=(uint32_t)(sampleRate*seconds);
    std::vector<char> wav(44u+(size_t)count*2u,0);
    std::memcpy(wav.data(),"RIFF",4); put32(wav,4,(uint32_t)wav.size()-8);
    std::memcpy(wav.data()+8,"WAVEfmt ",8); put32(wav,16,16);
    put16(wav,20,1); put16(wav,22,1); put32(wav,24,sampleRate);
    put32(wav,28,sampleRate*2); put16(wav,32,2); put16(wav,34,16);
    std::memcpy(wav.data()+36,"data",4); put32(wav,40,count*2);
    float phase=0.0f;
    for(uint32_t i=0;i<count;++i) {
        const float t=(float)i/(float)juce::jmax(1u,count-1);
        const float freq=startHz+(endHz-startHz)*t;
        phase += juce::MathConstants<float>::twoPi*freq/(float)sampleRate;
        const float envelope=std::pow(1.0f-t,1.8f);
        const float square=std::sin(phase)>=0.0f?1.0f:-1.0f;
        const int16_t sample=(int16_t)(square*envelope*4200.0f);
        put16(wav,44u+(size_t)i*2u,(uint16_t)sample);
    }
    return wav;
}
#endif
}

void CraftRecipePicker::paint(juce::Graphics& g) {
    auto bounds=getLocalBounds();
    g.setColour(juce::Colour(0xff171923)); g.fillRect(bounds);
    g.setColour(juce::Colour(0xffb38be8)); g.drawRect(bounds,3);
    const auto& all=craft::recipes();
    const int gap=7, outer=9;
    const int cw=(getWidth()-outer*2-gap*2)/3;
    const int ch=(getHeight()-outer*2-gap*2)/3;
    for(int i=0;i<(int)all.size();++i) {
        const int col=i%3,row=i/3;
        juce::Rectangle<int> card(outer+col*(cw+gap),outer+row*(ch+gap),cw,ch);
        g.setColour(juce::Colour(0xff34313f)); g.fillRect(card);
        g.setColour(juce::Colour(0xff81728f)); g.drawRect(card,1);
        const auto& pair=all[(size_t)i].pair;
        const int iconSize=juce::jmin(31,cw/4);
        const int iconY=card.getY()+9;
        const int mid=card.getCentreX();
        look.drawIngredientIcon(g,{(float)(mid-iconSize-7),(float)iconY,(float)iconSize,(float)iconSize},pair[0]);
        g.setColour(juce::Colour(0xffffd86a)); g.setFont(juce::Font(13.0f,juce::Font::bold));
        g.drawText("+",mid-7,iconY+4,14,20,juce::Justification::centred);
        look.drawIngredientIcon(g,{(float)(mid+7),(float)iconY,(float)iconSize,(float)iconSize},pair[1]);
        g.setColour(juce::Colours::white); g.setFont(juce::Font(juce::jlimit(10.0f,13.0f,(float)ch*0.14f),juce::Font::bold));
        g.drawFittedText(all[(size_t)i].name,card.reduced(5).withTrimmedTop(47),juce::Justification::centred,2);
    }
}
void CraftRecipePicker::mouseUp(const juce::MouseEvent& e) {
    const int gap=7,outer=9,cw=(getWidth()-outer*2-gap*2)/3,ch=(getHeight()-outer*2-gap*2)/3;
    const auto p=e.getPosition();
    for(int i=0;i<9;++i) {
        const int col=i%3,row=i/3;
        juce::Rectangle<int> card(outer+col*(cw+gap),outer+row*(ch+gap),cw,ch);
        if(card.contains(p)){if(onSelect)onSelect(i);return;}
    }
}

void MinecraftCraftLookAndFeel::drawButtonBackground(juce::Graphics& g, juce::Button& b,
        const juce::Colour&, bool over, bool down) {
    auto r=b.getLocalBounds().toFloat();
    const auto face=down?juce::Colour(0xff555555):(over?juce::Colour(0xff8b8b8b):juce::Colour(0xff707070));
    g.setColour(juce::Colour(0xff202020)); g.fillRect(r.translated(0,3));
    g.setColour(juce::Colour(0xff171717)); g.fillRect(r);
    g.setColour(juce::Colour(0xffeeeeee)); g.fillRect(r.removeFromTop(2));
    g.setColour(juce::Colour(0xff444444)); g.fillRect(r.removeFromLeft(2));
    auto body=b.getLocalBounds().toFloat().reduced(3.0f);
    g.setColour(face); g.fillRect(body);
    g.setColour(down?juce::Colour(0xff303030):juce::Colour(0xffb7b7b7));
    g.drawRect(body,1.0f);
}
void MinecraftCraftLookAndFeel::drawButtonText(juce::Graphics& g, juce::TextButton& b,
        bool over, bool down) {
    g.setColour(down?juce::Colour(0xffdddddd):juce::Colours::white);
    g.setFont(juce::Font(juce::jlimit(10.0f,15.0f,(float)b.getHeight()*0.43f),juce::Font::bold));
    g.drawFittedText(b.getButtonText(),b.getLocalBounds().reduced(5,1),
                     juce::Justification::centred,1);
}
void MinecraftCraftLookAndFeel::drawRotarySlider(juce::Graphics& g,int x,int y,int w,int h,
        float pos,float start,float end,juce::Slider&) {
    const float d=(float)juce::jmin(w,h)-12.0f;
    auto r=juce::Rectangle<float>((float)x+((float)w-d)*0.5f,(float)y+((float)h-d)*0.5f,d,d);
    g.setColour(juce::Colour(0xff202020)); g.fillEllipse(r.translated(0,3));
    g.setColour(juce::Colour(0xff555555)); g.fillEllipse(r);
    g.setColour(juce::Colour(0xffbdbdbd)); g.drawEllipse(r,2.0f);
    const float angle=start+pos*(end-start);
    auto centre=r.getCentre();
    const float radius=d*0.36f;
    juce::Path pointer; pointer.addRectangle(-2.0f,-radius,4.0f,radius*0.68f);
    g.setColour(juce::Colour(0xffffd86a));
    g.fillPath(pointer,juce::AffineTransform::rotation(angle).translated(centre.x,centre.y));
}

CrayLdrCraftAudioProcessorEditor::CrayLdrCraftAudioProcessorEditor(CrayLdrCraftAudioProcessor& p)
    : juce::AudioProcessorEditor(&p), processor(p) {
    setSize(1100,760);
    setResizable(true,true);
    setResizeLimits(820,620,1600,1100);
    setLookAndFeel(&minecraftLookAndFeel);

   #if defined(CRAFT_MINECRAFT_ASSET_DIR)
    auto root=juce::File(CRAFT_MINECRAFT_ASSET_DIR);
   #else
    auto root=juce::File::getCurrentWorkingDirectory().getChildFile("Resources/MinecraftAssets");
   #endif
    if(!root.isDirectory())
        root=juce::File::getSpecialLocation(juce::File::currentExecutableFile)
                 .getParentDirectory().getChildFile("Resources/MinecraftAssets");
    look.loadFrom(root);

    title.setText("CRAY LDR CRAFT",juce::dontSendNotification);
    title.setColour(juce::Label::textColourId,juce::Colours::white);
    title.setJustificationType(juce::Justification::centred);
    title.setFont(juce::Font(25.0f,juce::Font::bold));
    addAndMakeVisible(title);

    recipe.setColour(juce::Label::textColourId,juce::Colour(0xffffd86a));
    recipe.setJustificationType(juce::Justification::centred);
    recipe.setFont(juce::Font(19.0f,juce::Font::bold));
    addAndMakeVisible(recipe);

    status.setColour(juce::Label::textColourId,juce::Colour(0xffeeeeee));
    status.setJustificationType(juce::Justification::centredLeft);
    status.setFont(juce::Font(13.0f));
    addAndMakeVisible(status);

    meterLabel.setColour(juce::Label::textColourId,juce::Colours::white);
    meterLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(meterLabel);

    mixLabel.setText("MIX",juce::dontSendNotification);
    mixLabel.setColour(juce::Label::textColourId,juce::Colours::white);
    mixLabel.setJustificationType(juce::Justification::centred);
    mixLabel.setFont(juce::Font(16.0f,juce::Font::bold));
    addAndMakeVisible(mixLabel);

    for(auto* b:{&craftButton,&comboButton,&clearButton,&bypassButton,&soundButton}) {
        b->setLookAndFeel(&minecraftLookAndFeel);
        addAndMakeVisible(*b);
    }
    bypassButton.setClickingTogglesState(true);
    bypassButton.onClick=[this] { playUiSound(0); };
    soundButton.onClick=[this] {
        soundEnabled=!soundEnabled;
        soundButton.setButtonText(soundEnabled?"SOUND ON":"SOUND OFF");
        statusMessage=soundEnabled?"CRAFTING SOUNDS ENABLED":"CRAFTING SOUNDS MUTED";
        status.setText(statusMessage,juce::dontSendNotification);
        if(soundEnabled) playUiSound(0);
        repaint();
    };
    craftButton.onClick=[this] {
        processor.applyRecipe();
        refreshRecipe();
        statusMessage="CRAFT COMPLETE  |  EFFECTS AT 100% INTERNAL MIX";
        status.setText(statusMessage,juce::dontSendNotification);
        craftFlash=1.0f; spawnCraftBurst(); playUiSound(1);
    };
    clearButton.onClick=[this] {
        processor.clearGrid();
        refreshRecipe();
        statusMessage="CRAFTING GRID CLEARED";
        status.setText(statusMessage,juce::dontSendNotification);
        craftFlash=0.5f; playUiSound(0); repaint();
    };
    recipePicker.onSelect=[this](int choice) {
        const auto& all=craft::recipes();
        if(choice<0||choice>=(int)all.size())return;
        processor.clearGrid();
        const auto pair=all[(size_t)choice].pair;
        processor.setSlot(1,pair[0]);
        processor.setSlot(7,pair[1]);
        processor.applyRecipe();
        selectedIngredient=craft::Ingredient::none;
        hoveringResult=true;
        recipePicker.setVisible(false);
        refreshRecipe();
        statusMessage="RECIPE SELECTED  |  "+recipe.getText();
        status.setText(statusMessage,juce::dontSendNotification);
        craftFlash=1.0f; spawnCraftBurst(); playUiSound(2); repaint();
    };
    comboButton.onClick=[this] {
        const bool open=!recipePicker.isVisible();
        recipePicker.setVisible(open);
        if(open) {
            recipePicker.toFront(true);
            statusMessage="CHOOSE A RECIPE — ICONS SHOW BOTH INGREDIENTS";
            playUiSound(0);
        } else playUiSound(0);
        status.setText(statusMessage,juce::dontSendNotification);
        repaint();
    };

    wet.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    wet.setTextBoxStyle(juce::Slider::NoTextBox,false,0,0);
    wet.setRange(0.0,1.0,0.01);
    wet.setDoubleClickReturnValue(true,1.0);
    wet.setLookAndFeel(&minecraftLookAndFeel);
    wet.setTooltip("Global Mix: 0% original signal, 100% processed chain");
    addAndMakeVisible(wet);
    wetAttachment=std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(processor.apvts,"wet",wet);
    wet.onDragStart=[this] { playUiSound(0); };
    addAndMakeVisible(recipePicker);
    recipePicker.setVisible(false);

    bypassAttachment=std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(processor.apvts,"bypass",bypassButton);

    refreshRecipe();
    statusMessage="DRAG ITEMS INTO THE GRID OR OPEN RECIPES";
    status.setText(statusMessage,juce::dontSendNotification);
    startTimerHz(30);
}
CrayLdrCraftAudioProcessorEditor::~CrayLdrCraftAudioProcessorEditor() {
    setLookAndFeel(nullptr);
    for(auto* b:{&craftButton,&comboButton,&clearButton,&bypassButton,&soundButton}) b->setLookAndFeel(nullptr);
    wet.setLookAndFeel(nullptr);
}
void CrayLdrCraftAudioProcessorEditor::refreshRecipe() {
    recipe.setText(processor.getRecipeName(),juce::dontSendNotification);
}
void CrayLdrCraftAudioProcessorEditor::playUiSound(int type) {
   #if JUCE_WINDOWS
    if(!soundEnabled) return;
    static const std::array<std::vector<char>,3> tones{{
        makeUiTone(740.0f,980.0f,0.075f),
        makeUiTone(520.0f,1040.0f,0.19f),
        makeUiTone(880.0f,1320.0f,0.14f)
    }};
    const auto& wav=tones[(size_t)juce::jlimit(0,2,type)];
    ::PlaySoundW(reinterpret_cast<LPCWSTR>(wav.data()),nullptr,SND_MEMORY|SND_ASYNC|SND_NODEFAULT);
   #else
    juce::ignoreUnused(type);
   #endif
}
void CrayLdrCraftAudioProcessorEditor::spawnCraftBurst() {
    const float scale=juce::jmin((float)(getWidth()-520)/176.0f,(float)(getHeight()-210)/166.0f);
    const float ox=30.0f+133.0f*scale, oy=96.0f+44.0f*scale;
    for(size_t i=0;i<particles.size();++i) {
        const float a=(float)i/(float)particles.size()*juce::MathConstants<float>::twoPi;
        const float speed=35.0f+(float)(i%5)*13.0f;
        particles[i]={ox,oy,std::cos(a)*speed,std::sin(a)*speed-25.0f,0.65f};
    }
    repaint();
}
void CrayLdrCraftAudioProcessorEditor::paint(juce::Graphics& g) {
    gifBackground.draw(g,getLocalBounds().toFloat());
    // Translucent pixel panels keep controls readable while leaving the world visible.
    g.setColour(juce::Colour(0xff14283b).withAlpha(0.68f)); g.fillRect(0,0,getWidth(),62);
    g.setColour(juce::Colour(0xff0d1b27).withAlpha(0.72f)); g.fillRect(0,62,getWidth(),5);
    g.setColour(juce::Colour(0xff152b38).withAlpha(0.46f));
    g.fillRect(600,120,juce::jmax(0,getWidth()-620),juce::jmax(0,getHeight()-145));
    g.setColour(juce::Colour(0xffa6c8d8).withAlpha(0.48f));
    g.drawRect(600.0f,120.0f,(float)juce::jmax(0,getWidth()-620),(float)juce::jmax(0,getHeight()-145),2.0f);
    g.setColour(juce::Colour(0xff0d1b27).withAlpha(0.72f)); g.fillRect(20,getHeight()-50,getWidth()-40,40);
    g.setColour(juce::Colour(0xffa0c6d9).withAlpha(0.65f)); g.drawRect(getLocalBounds().toFloat().reduced(3.0f),4.0f);

    const float scale=juce::jmin((float)(getWidth()-520)/176.0f,(float)(getHeight()-210)/166.0f);
    const float tableX=30.0f,tableY=105.0f,tableW=176.0f*scale,tableH=166.0f*scale;
    look.drawWorkbench(g,{tableX,tableY,tableW,tableH});
    const auto slots=processor.getSlots();

    for(int i=0;i<9;++i) {
        const bool selected=(hoverCell==i);
        if(selected) {
            g.setColour(juce::Colours::white.withAlpha(0.28f));
            g.fillRect(cells[(size_t)i].toFloat());
        }
        const auto id=slots[(size_t)i];
        if(id!=craft::Ingredient::none)
            look.drawIngredientIcon(g,cells[(size_t)i].toFloat().reduced(8.0f),id);
    }

    auto result=juce::Rectangle<float>(tableX+124.0f*scale,tableY+35.0f*scale,18.0f*scale,18.0f*scale);
    const auto recipeName=craft::recipeFor(slots);
    craft::Ingredient resultIcon=craft::Ingredient::none;
    if(recipeName=="Echo Chamber")resultIcon=craft::Ingredient::delay;
    else if(recipeName=="Slowed + Reverb"||recipeName=="Dream")resultIcon=craft::Ingredient::pitch;
    else if(recipeName=="Underwater"||recipeName=="Old Radio")resultIcon=craft::Ingredient::filter;
    else if(recipeName=="Dub Echo")resultIcon=craft::Ingredient::delay;
    else if(recipeName=="Lo-Fi")resultIcon=craft::Ingredient::saturation;
    else if(recipeName=="Shimmer")resultIcon=craft::Ingredient::chorus;
    else if(recipeName=="Wasteland")resultIcon=craft::Ingredient::distortion;
    else for(auto id:slots)if(id!=craft::Ingredient::none){resultIcon=id;break;}
    if(resultIcon!=craft::Ingredient::none)look.drawIngredientIcon(g,result.reduced(3),resultIcon);

    for(int i=0;i<9;++i) {
        look.drawSlot(g,inventoryCells[(size_t)i].toFloat(),hoverInventory==i);
        look.drawIngredientIcon(g,inventoryCells[(size_t)i].toFloat().reduced(6.0f),(craft::Ingredient)(i+1));
    }

    if(dragIngredient>0) {
        const auto pos=getMouseXYRelative();
        look.drawIngredientIcon(g,{(float)pos.x-22.0f,(float)pos.y-22.0f,44.0f,44.0f},(craft::Ingredient)dragIngredient);
    }

    if(craftFlash>0.0f) {
        g.setColour(juce::Colour(0xffffe66d).withAlpha(craftFlash*0.55f));
        g.fillRect(result.expanded(5.0f));
    }
    for(const auto& p:particles) if(p.life>0.0f) {
        const float alpha=juce::jlimit(0.0f,1.0f,p.life/0.65f);
        g.setColour(juce::Colour(0xffffdf69).withAlpha(alpha));
        g.fillRect((int)p.x,(int)p.y,4,4);
    }

    const float mixIconX=(float)juce::jmax(650,getWidth()-310)+48.0f;
    look.drawIngredientIcon(g,{mixIconX,248.0f,34.0f,34.0f},craft::Ingredient::delay);
    g.setColour(juce::Colours::white);
    g.setFont(juce::Font(12.0f,juce::Font::bold));
    g.drawText(juce::String((int)std::round(wet.getValue()*100.0))+"%",
               juce::jmax(650,getWidth()-310),447,130,20,juce::Justification::centred);

    // Context panel: selected ingredient details or the final crafted recipe.
    const int infoX=620,infoY=480,infoW=juce::jmax(150,getWidth()-650),infoH=juce::jmax(70,getHeight()-540);
    g.setColour(juce::Colour(0xff171923).withAlpha(0.90f)); g.fillRect(infoX,infoY,infoW,infoH);
    g.setColour(juce::Colour(0xffb38be8).withAlpha(0.85f)); g.drawRect(infoX,infoY,infoW,infoH,2);
    auto infoIngredient=hoveredIngredient!=craft::Ingredient::none?hoveredIngredient:selectedIngredient;
    const auto currentSlots=processor.getSlots();
    const auto currentRecipe=craft::recipeFor(currentSlots);
    if(infoIngredient!=craft::Ingredient::none && !hoveringResult) {
        g.setColour(juce::Colour(0xffffd86a)); g.setFont(juce::Font(15.0f,juce::Font::bold));
        g.drawText("INGREDIENT  /  "+craft::ingredientName(infoIngredient),infoX+12,infoY+8,infoW-24,22,juce::Justification::centredLeft);
        juce::String detail=ingredientDescription(infoIngredient);
        int parameterSlot=-1;
        if(hoverCell>=0 && currentSlots[(size_t)hoverCell]==infoIngredient) parameterSlot=hoverCell;
        if(parameterSlot<0) for(int i=0;i<9;++i) if(currentSlots[(size_t)i]==infoIngredient){parameterSlot=i;break;}
        const auto amountValue=parameterSlot>=0?processor.apvts.getRawParameterValue(CrayLdrCraftAudioProcessor::moduleParamId(parameterSlot,"amount")):nullptr;
        const auto rateValue=parameterSlot>=0?processor.apvts.getRawParameterValue(CrayLdrCraftAudioProcessor::moduleParamId(parameterSlot,"rate")):nullptr;
        if(infoIngredient==craft::Ingredient::pitch) {
            const float semitones=juce::jmap(amountValue?amountValue->load():0.375f,-12.0f,12.0f);
            detail+="\n\nCURRENT SHIFT: "+juce::String(semitones,1)+" semitones ("+juce::String(semitones*100.0f,0)+" cents).";
            detail+="\nPitch changes; playback duration is preserved. No tempo slowdown.";
        } else if(parameterSlot>=0) {
            detail+="\n\nAMOUNT: "+juce::String((amountValue?amountValue->load():0.5f)*100.0f,0)+"%";
            if(rateValue) detail+="    RATE: "+juce::String(rateValue->load()*100.0f,0)+"%";
        }
        g.setColour(juce::Colour(0xffe6e1ef)); g.setFont(juce::Font(12.0f));
        g.drawFittedText(detail,infoX+12,infoY+34,infoW-24,infoH-42,juce::Justification::topLeft,7);
    } else {
        g.setColour(juce::Colour(0xffffd86a)); g.setFont(juce::Font(15.0f,juce::Font::bold));
        g.drawText("CRAFT RESULT  /  "+currentRecipe,infoX+12,infoY+8,infoW-24,22,juce::Justification::centredLeft);
        juce::String detail;
        if(currentSlots[0]==craft::Ingredient::none && currentRecipe=="Empty recipe") detail=recipeDescription(currentRecipe);
        else if(currentRecipe=="Pitch"||currentRecipe=="Filter"||currentRecipe=="Reverb"||currentRecipe=="Delay"||currentRecipe=="Chorus"||currentRecipe=="Distortion"||currentRecipe=="Saturation"||currentRecipe=="Noise"||currentRecipe=="Compressor") {
            for(auto id:currentSlots) if(id!=craft::Ingredient::none){detail=ingredientDescription(id);if(id==craft::Ingredient::pitch)detail+="\n\nDefault shift: -3 semitones (-300 cents), duration preserved.";break;}
        } else detail=recipeDescription(currentRecipe);
        juce::String chainText="\n\nCHAIN: ";
        bool first=true;
        for(auto id:craft::orderedChain(currentSlots)){if(!first)chainText+="  >  ";chainText+=craft::ingredientName(id);first=false;}
        if(!first) detail+=chainText;
        g.setColour(juce::Colour(0xffe6e1ef)); g.setFont(juce::Font(12.0f));
        g.drawFittedText(detail,infoX+12,infoY+34,infoW-24,infoH-42,juce::Justification::topLeft,7);
    }

    if(hoveredIngredient!=craft::Ingredient::none) {
        const auto mouse=getMouseXYRelative();
        const juce::String name=craft::ingredientName(hoveredIngredient);
        const juce::String desc=ingredientDescription(hoveredIngredient);
        const int tw=juce::jmin(300,getWidth()-20), th=58;
        const int tx=juce::jlimit(10,getWidth()-tw-10,mouse.x-tw/2);
        const int ty=juce::jlimit(10,getHeight()-th-10,mouse.y-th-12);
        g.setColour(juce::Colour(0xff24133e)); g.fillRect(tx,ty,tw,th);
        g.setColour(juce::Colour(0xffb38be8)); g.drawRect(tx,ty,tw,th,2);
        g.setColour(juce::Colours::white); g.setFont(juce::Font(14.0f,juce::Font::bold));
        g.drawText(name,tx+9,ty+5,tw-18,18,juce::Justification::centredLeft);
        g.setColour(juce::Colour(0xffd8c8ed)); g.setFont(juce::Font(11.0f));
        g.drawFittedText(desc,tx+9,ty+25,tw-18,27,juce::Justification::centredLeft,2);
    }
}
void CrayLdrCraftAudioProcessorEditor::resized() {
    const int w=getWidth(),h=getHeight();
    title.setBounds(20,8,w-40,43);
    comboButton.setBounds(w-280,76,145,32);
    recipePicker.setBounds(620,112,juce::jmin(460,w-640),juce::jmin(360,h-150));
    craftButton.setBounds(w-420,76,120,32);
    clearButton.setBounds(w-125,76,105,32);
    bypassButton.setBounds(w-125,116,105,30);
    soundButton.setBounds(w-125,154,105,30);
    recipe.setBounds(620,140,w-650,36);
    status.setBounds(30,h-39,w-60,24);
    meterLabel.setBounds(620,190,w-650,24);

    const int mixX=juce::jmax(650,w-310);
    wet.setBounds(mixX,290,130,130);
    mixLabel.setBounds(mixX,420,130,24);

    const float scale=juce::jmin((float)(w-520)/176.0f,(float)(h-210)/166.0f);
    const int sx=30+(int)(30.0f*scale), sy=105+(int)(17.0f*scale);
    const int cell=(int)(18.0f*scale);
    for(int i=0;i<9;++i)
        cells[(size_t)i]={sx+(i%3)*(cell+(int)scale),sy+(i/3)*(cell+(int)scale),cell,cell};
    const int ix=30+(int)(8.0f*scale), iy=105+(int)(84.0f*scale), itemSize=(int)(18.0f*scale);
    for(int i=0;i<9;++i)
        inventoryCells[(size_t)i]={ix+i*itemSize,iy,itemSize,itemSize};
}
void CrayLdrCraftAudioProcessorEditor::timerCallback() {
    // The editor timer runs at 30 Hz; advance the GIF on every UI tick.
    gifBackground.advance(33);
    const auto in=juce::Decibels::gainToDecibels(processor.getInputPeak(),-100.0f);
    const auto out=juce::Decibels::gainToDecibels(processor.getOutputPeak(),-100.0f);
    meterLabel.setText("IN  "+juce::String(in,1)+" dBFS      OUT  "+juce::String(out,1)+" dBFS",
                       juce::dontSendNotification);
    bool active=false;
    for(auto& p:particles) if(p.life>0.0f) {
        constexpr float dt=1.0f/30.0f;
        p.x+=p.vx*dt; p.y+=p.vy*dt; p.vy+=75.0f*dt; p.life-=dt;
        active=true;
    }
    if(craftFlash>0.0f) { craftFlash=juce::jmax(0.0f,craftFlash-0.035f); active=true; }
    juce::ignoreUnused(active);
    worldPhase=std::fmod(worldPhase+1.0f/30.0f,10000.0f);
    repaint();
}
void CrayLdrCraftAudioProcessorEditor::mouseDown(const juce::MouseEvent& e) {
    const auto p=e.getPosition();
    if(recipePicker.isVisible() && !recipePicker.getBounds().contains(p)) recipePicker.setVisible(false);
    const float scale=juce::jmin((float)(getWidth()-520)/176.0f,(float)(getHeight()-210)/166.0f);
    const juce::Rectangle<int> result((int)(30.0f+124.0f*scale),(int)(105.0f+35.0f*scale),(int)(18.0f*scale),(int)(18.0f*scale));
    if(result.contains(p)) { hoveringResult=true;selectedIngredient=craft::Ingredient::none;playUiSound(0);repaint();return; }
    hoveringResult=false;
    const auto slots=processor.getSlots();
    for(int i=0;i<9;++i) {
        if(inventoryCells[(size_t)i].contains(p)) {
            dragIngredient=i+1;selectedIngredient=(craft::Ingredient)(i+1);playUiSound(0);repaint();return;
        }
        if(cells[(size_t)i].contains(p)) {
            dragIngredient=-i-1;selectedIngredient=slots[(size_t)i];playUiSound(0);repaint();return;
        }
    }
}
void CrayLdrCraftAudioProcessorEditor::mouseDrag(const juce::MouseEvent&) { repaint(); }
void CrayLdrCraftAudioProcessorEditor::mouseUp(const juce::MouseEvent& e) {
    const auto p=e.getPosition();
    bool placed=false;
    if(dragIngredient>0) {
        for(int i=0;i<9;++i) if(cells[(size_t)i].contains(p)) {
            processor.setSlot(i,(craft::Ingredient)dragIngredient);
            selectedIngredient=(craft::Ingredient)dragIngredient;placed=true;break;
        }
    } else if(dragIngredient<0) {
        const int source=-dragIngredient-1;
        bool droppedOnGrid=false;
        for(int i=0;i<9;++i) if(cells[(size_t)i].contains(p)) {
            droppedOnGrid=true;
            if(i!=source) processor.swapSlots(source,i);
            selectedIngredient=processor.getSlots()[(size_t)i];placed=true;break;
        }
        if(!droppedOnGrid) {processor.setSlot(source,craft::Ingredient::none);selectedIngredient=craft::Ingredient::none;}
    }
    dragIngredient=0;
    refreshRecipe();
    if(placed)playUiSound(1);
    repaint();
}
void CrayLdrCraftAudioProcessorEditor::mouseMove(const juce::MouseEvent& e) {
    int nextCell=-1,nextInventory=-1;
    for(int i=0;i<9;++i) {
        if(cells[(size_t)i].contains(e.getPosition())) nextCell=i;
        if(inventoryCells[(size_t)i].contains(e.getPosition())) nextInventory=i;
    }
    const float scale=juce::jmin((float)(getWidth()-520)/176.0f,(float)(getHeight()-210)/166.0f);
    const juce::Rectangle<int> result((int)(30.0f+124.0f*scale),(int)(105.0f+35.0f*scale),(int)(18.0f*scale),(int)(18.0f*scale));
    const bool nextResult=result.contains(e.getPosition());
    if(nextCell==hoverCell && nextInventory==hoverInventory && nextResult==hoveringResult)return;
    hoverCell=nextCell;hoverInventory=nextInventory;hoveringResult=nextResult;
    hoveredIngredient=craft::Ingredient::none;
    if(nextCell>=0)hoveredIngredient=processor.getSlots()[(size_t)nextCell];
    else if(nextInventory>=0)hoveredIngredient=(craft::Ingredient)(nextInventory+1);
    repaint();
}
void CrayLdrCraftAudioProcessorEditor::mouseExit(const juce::MouseEvent&) {
    hoverCell=-1;hoverInventory=-1;hoveredIngredient=craft::Ingredient::none;hoveringResult=false;repaint();
}
