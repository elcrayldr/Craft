#include "RecipeBook.h"
namespace craft {
const std::array<Recipe,9>& recipes(){ static const std::array<Recipe,9> r{{
 {"Echo Chamber",{Ingredient::delay,Ingredient::reverb}},
 {"Slowed + Reverb",{Ingredient::pitch,Ingredient::reverb}},
 {"Underwater",{Ingredient::filter,Ingredient::reverb}},
 {"Dub Echo",{Ingredient::delay,Ingredient::filter}},
 {"Lo-Fi",{Ingredient::saturation,Ingredient::noise}},
 {"Dream",{Ingredient::delay,Ingredient::pitch}},
 {"Shimmer",{Ingredient::pitch,Ingredient::chorus}},
 {"Wasteland",{Ingredient::distortion,Ingredient::noise}},
 {"Old Radio",{Ingredient::filter,Ingredient::distortion}}
 }}; return r; }
juce::String ingredientName(Ingredient i){switch(i){
 case Ingredient::pitch:return "Pitch";case Ingredient::filter:return "Filter";case Ingredient::reverb:return "Reverb";case Ingredient::delay:return "Delay";case Ingredient::chorus:return "Chorus";case Ingredient::distortion:return "Distortion";case Ingredient::saturation:return "Saturation";case Ingredient::noise:return "Noise";case Ingredient::compressor:return "Compressor";default:return "Empty";}}
std::vector<Ingredient> orderedChain(const std::array<Ingredient,9>& slots){std::vector<Ingredient> v;for(auto x:slots)if(x!=Ingredient::none)v.push_back(x);return v;}
juce::String recipeFor(const std::array<Ingredient,9>& slots){auto v=orderedChain(slots);if(v.empty())return "Empty recipe";if(v.size()==1)return ingredientName(v[0]);if(v.size()==2)for(auto&r:recipes())if((r.pair[0]==v[0]&&r.pair[1]==v[1])||(r.pair[0]==v[1]&&r.pair[1]==v[0]))return r.name;return "Custom mix ("+juce::String((int)v.size())+" ingredients)";}
}
