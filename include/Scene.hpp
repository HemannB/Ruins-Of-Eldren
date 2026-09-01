#ifndef RUINS_OF_ELDREN_SCENE_HPP
#define RUINS_OF_ELDREN_SCENE_HPP

#include "Player.hpp"

class Scene final {
public:
  void movePlayer(float directionX, float directionZ, float deltaTime);
  void render(int framebufferWidth, int framebufferHeight) const;
  int playerHealth() const;
  int playerMaximumHealth() const;

private:
  static void drawGround();
  static void drawVillage();
  static void drawPath();
  static void drawRuins();

  Player player_;
};

#endif
