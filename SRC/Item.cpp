#include "Item.h"
#include "HypixelApi.h"
#include <algorithm>
#include <cctype>

HypixelClient Item::hypixel;

Item::Item(string ID) {
  this->ID = ID;
  this->name = ID;
  this->count = 1;

  for (int i = 0; i < name.size(); i++) {
    char *c = &name[i];
    if (*c == '_') {
      *c = ' ';
    } else {
      if (i > 0 && name[i - 1] != ' ') {
        *c = tolower(*c);
      }
    }
  }
}

Item::Item(string ID, int count) {
  this->ID = ID;
  this->count = count;

  for (int i = 0; i < name.size(); i++) {
    char *c = &name[i];
    if (*c == '_') {
      *c = ' ';
    } else {
      if (i > 0 && name[i - 1] != ' ') {
        *c = tolower(*c);
      }
    }
  }
}

double Item::getPrice() {
  Price price = hypixel.getPrice(this->ID);
  return price.instaBuyPrice * count;
}

string Item::getName() const { return this->name; }
