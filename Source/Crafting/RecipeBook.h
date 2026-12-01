#pragma once
#include <JuceHeader.h>
namespace craft {
enum class Ingredient : int { none=0, pitch, filter, reverb, delay, chorus, distortion, saturation, noise, compressor };
struct Recipe { const char* name; std::array<Ingredient,2> pair; };
const std::array<Recipe,9>& recipes();
juce::String ingredientName(Ingredient);
juce::String recipeFor(const std::array<Ingredient,9>&);
std::vector<Ingredient> orderedChain(const std::array<Ingredient,9>&);
}
