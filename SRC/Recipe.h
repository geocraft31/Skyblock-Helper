#ifndef RECIPE_H
#define RECIPE_H

#include "Item.h"
#include <vector>

using namespace std;

namespace RecipeType {

class Recipe {
protected:
  vector<Item> inputs;
  vector<Item> outputs;

public:
  Recipe(const vector<Item> &inputs, const vector<Item> &outputs);
  double getCost() const;
  double getProfit() const;
};

class ForgeRecipe : public Recipe {
public:
  ForgeRecipe(const vector<Item> &inputs, const Item &output, double duration,
              string reqs);

  string getName() const;
  double getMoneyHour() const;

private:
  double duration;
  string reqs;
};

const vector<ForgeRecipe> ForgeRecipeList = {
    ForgeRecipe({Item("ENCHANTED_DIAMOND_BLOCK", 2)}, {Item("REFINED_DIAMOND")},
                8, "HOTM 2"),
    ForgeRecipe({Item("ENCHANTED_MITHRIL", 160)}, {Item("REFINED_MITHRIL")}, 6,
                "HOTM 2"),
    ForgeRecipe({Item("ENCHANTED_TITANIUM", 16)}, {Item("REFINED_TITANIUM")},
                12, "HOTM 2"),
    ForgeRecipe({Item("ENCHANTED_UMBER", 160)}, {Item("REFINED_UMBER")}, 1,
                "Umber Collection 3 HOTM 7"),
    ForgeRecipe({Item("ENCHANTED_TUNGSTEN", 160)}, {Item("REFINED_TUNGSTEN")},
                1, "Tungsten Collection 3 HOTM 7"),
    ForgeRecipe({Item("GLACITE_JEWEL", 3)}, {Item("BEJEWELED_HANDLE")},
                30.0 / 60 / 60, "HOTM 2"),
    ForgeRecipe({Item("TREASURITE", 10), Item("ENCHANTED_IRON_BLOCK", 1),
                 Item("ENCHANTED_REDSTONE_BLOCK", 3), Item("GOLDEN_PLATE", 1)},
                {Item("DRILL_MOTOR")}, 24 + 6, "HOTM 2"),
    // ForgeRecipe({Item("ENCHANTED_COAL_BLOCK", 2)}, {Item("FUEL_CANISTER")},
    // 10,
    //             "HOTM 2"),
};
}; // namespace RecipeType

#endif
