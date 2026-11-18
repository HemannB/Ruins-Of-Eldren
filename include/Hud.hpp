#pragma once
#include "Player.hpp"
#include "Gameplay.hpp"

class Hud final {
public:
  void render(int width, int height, const Player &player,
              const GamePlay &gameplay, bool swordEquipped) const;
};
