#include "../Source/Crafting/RecipeBook.h"
#include <iostream>
#include <array>
#include <string>
int main(){
 using craft::Ingredient;
 const std::array<std::array<Ingredient,2>,9> pairs{{
  {{Ingredient::delay,Ingredient::reverb}},{{Ingredient::pitch,Ingredient::reverb}},
  {{Ingredient::filter,Ingredient::reverb}},{{Ingredient::delay,Ingredient::filter}},
  {{Ingredient::saturation,Ingredient::noise}},{{Ingredient::delay,Ingredient::pitch}},
  {{Ingredient::pitch,Ingredient::chorus}},{{Ingredient::distortion,Ingredient::noise}},
  {{Ingredient::filter,Ingredient::distortion}}
 }};
 const char* names[9]={"Echo Chamber","Slowed + Reverb","Underwater","Dub Echo","Lo-Fi","Dream","Shimmer","Wasteland","Old Radio"};
 int failures=0;
 for(size_t n=0;n<pairs.size();++n){
  for(int reverse=0;reverse<2;++reverse){
   std::array<Ingredient,9> slots{};slots[1]=pairs[n][(size_t)reverse];slots[7]=pairs[n][(size_t)(1-reverse)];
   if(craft::recipeFor(slots)!=names[n]){std::cerr<<"Recipe mismatch: "<<names[n]<<" reverse="<<reverse<<"\n";++failures;}
  }
 }
 std::array<Ingredient,9> duplicates{};duplicates[0]=Ingredient::delay;duplicates[8]=Ingredient::delay;
 if(craft::recipeFor(duplicates)!="Custom mix (2 ingredients)"){std::cerr<<"Duplicate handling failed\n";++failures;}
 std::array<Ingredient,9> ordered{};ordered[0]=Ingredient::pitch;ordered[4]=Ingredient::filter;ordered[8]=Ingredient::reverb;
 auto chain=craft::orderedChain(ordered);
 if(chain.size()!=3||chain[0]!=Ingredient::pitch||chain[1]!=Ingredient::filter||chain[2]!=Ingredient::reverb){std::cerr<<"Row-major chain order failed\n";++failures;}
 std::array<Ingredient,9> empty{};
 if(craft::recipeFor(empty)!="Empty recipe"){std::cerr<<"Empty recipe failed\n";++failures;}
 if(failures){std::cerr<<failures<<" test(s) failed\n";return 1;}
 std::cout<<"All CRAFT recipe tests passed\n";return 0;
}
