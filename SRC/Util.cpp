#include "Util.h"
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <sstream>
#include <string>
using namespace std;

string formatDouble(double value, int decimals) {
  bool negative = value < 0;
  value = std::abs(value);

  double rounded =
      std::round(value * std::pow(10, decimals)) / std::pow(10, decimals);

  long long intPart = static_cast<long long>(rounded);
  double fracPart = rounded - intPart;

  std::string intStr = std::to_string(intPart);
  std::string formattedInt;
  int count = 0;

  for (auto it = intStr.rbegin(); it != intStr.rend(); ++it) {
    if (count && count % 3 == 0)
      formattedInt.push_back('.');
    formattedInt.push_back(*it);
    count++;
  }
  std::reverse(formattedInt.begin(), formattedInt.end());

  if (decimals > 0) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(decimals) << fracPart;
    std::string decStr = oss.str().substr(1); // remove leading '0'
    formattedInt += decStr;
  }

  if (negative)
    formattedInt = "-" + formattedInt;

  return formattedInt;
}
