#ifndef FORGE_H
#define FORGE_H

#include <functional>
class Forge {
private:
public:
  Forge();
  void render(std::function<void()> onReturn);
};

#endif
