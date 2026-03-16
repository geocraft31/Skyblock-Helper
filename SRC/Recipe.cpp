#include "Recipe.h"
#include <cmath>
#include <iostream>
#include <vector>

RecipeType::Recipe::Recipe(const vector<Item> &inputs,
                           const vector<Item> &outputs) {
  this->inputs = inputs;
  this->outputs = outputs;
}

RecipeType::ForgeRecipe::ForgeRecipe(const vector<Item> &inputs,
                                     const Item &output, double duration,
                                     string reqs)
    : Recipe(inputs, {output}) {
  this->duration = duration;
  this->reqs = reqs;
}

double RecipeType::Recipe::getCost() const {
  double cost = 0;
  for (auto item : inputs) {
    cost += item.getPrice();
  }
  return cost;
}

double RecipeType::Recipe::getProfit() const {
  double profit = 0;
  for (auto item : outputs) {
    profit += item.getPrice();
  }
  return profit;
}

string RecipeType::ForgeRecipe::getName() const {
  return this->outputs[0].getName();
}

double RecipeType::ForgeRecipe::getMoneyHour() const {
  return (this->getProfit() - this->getCost()) / duration;
}
