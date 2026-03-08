#ifndef HYPIXEL_API_H
#define HYPIXEL_API_H

#include <curl/curl.h>
#include <nlohmann/json.hpp>
#include <string>
#include <vector>

using namespace std;

struct Price {
  double instaSellPrice;
  double instaBuyPrice;
  double lowestBinPrice;
};

class HypixelClient {

private:
  nlohmann::json bazaar;
  nlohmann::json bazaarProducts;

  int loadBazaar();

public:
  HypixelClient();
  Price getPrice(const string &itemID) const;
};

#endif
