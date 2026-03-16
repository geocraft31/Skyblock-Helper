#include "HypixelApi.h"
#include <exception>
#include <iostream>
#include <nlohmann/json_fwd.hpp>

size_t WriteCallback(void *ptr, size_t size, size_t nmemb, string *data) {
  data->append((char *)ptr, size * nmemb);
  return size * nmemb;
}

HypixelExcpetions::ItemNotFound::ItemNotFound(const char *msg) {
  message = msg;
};
const char *HypixelExcpetions::ItemNotFound::what() const noexcept {
  return message.c_str();
};

HypixelClient::HypixelClient() {
  loadBazaar();
  bazaarProducts = bazaar["products"];
}

int HypixelClient::loadBazaar() {
  CURL *curl = curl_easy_init();
  if (curl) {
    curl_easy_setopt(curl, CURLOPT_URL,
                     "https://api.hypixel.net/v2/skyblock/bazaar");

    string response;
    string header;
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
    curl_easy_setopt(curl, CURLOPT_HEADERDATA, &header);

    CURLcode res = curl_easy_perform(curl);

    if (res == CURLE_OK) {
      this->bazaar = nlohmann::json::parse(response);
    } else {
      string msg = "Error getting bazaar data: ";
      throw runtime_error(msg + curl_easy_strerror(res));
    }

    curl_easy_cleanup(curl);
    return res;
  }
  return -1;
}

Price HypixelClient::getBazaarPrice(const string &itemID) const {
  try {
    Price price;
    nlohmann::json item = bazaarProducts.at(itemID);
    nlohmann::json status = item["quick_status"];
    price.instaBuyPrice = status["buyPrice"];
    price.instaSellPrice = status["sellPrice"];
    return price;
  } catch (exception e) {
    throw HypixelExcpetions::ItemNotFound("Item not found in bazaar");
  }
}

Price HypixelClient::getAuctionPrice(const string &itemID) const {}

Price HypixelClient::getPrice(const string &itemID) const {
  Price price;

  try {
    price = getBazaarPrice(itemID);
  } catch (HypixelExcpetions::ItemNotFound e) {
    price = getAuctionPrice(itemID);
  }

  return price;
}
