#ifndef ITEM_H
#define ITEM_H

#include "HypixelApi.h"
#include <string>

using namespace std;

class Item {

private:
  static HypixelClient hypixel;

  bool isBazzar;
  bool isAuctionable;

  Price price;
  string name;
  string ID;
  int count;

  void calculatePrize();

public:
  Item(string ID);
  Item(string ID, int count);

  double getPrice();
  string getName() const;
};

#endif
