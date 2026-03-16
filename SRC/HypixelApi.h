#ifndef HYPIXEL_API_H
#define HYPIXEL_API_H

#include <curl/curl.h>
#include <exception>
#include <nlohmann/json.hpp>
#include <string>
#include <vector>

using namespace std;

struct Price {
  double instaSellPrice;
  double instaBuyPrice;
  double lowestBinPrice;
};

namespace HypixelExcpetions {
class ItemNotFound : public exception {
private:
  string message;

public:
  ItemNotFound(const char *msg);
  const char *what() const noexcept;
};
} // namespace HypixelExcpetions

class HypixelClient {

private:
  nlohmann::json bazaar;
  nlohmann::json bazaarProducts;

  int loadBazaar();

  // Returns the bazaar price of an item
  // Throws error when item not in bazaar
  Price getBazaarPrice(const string &itemID) const;

  // Returns the lowest bin price of an item
  // Throws HypixelExcpetions::ItemNotFound when item not found
  Price getAuctionPrice(const string &itemID) const;

public:
  HypixelClient();
  Price getPrice(const string &itemID) const;
};

#endif
