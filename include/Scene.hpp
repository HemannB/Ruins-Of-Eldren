#ifndef RUINS_OF_ELDREN_SCENE_HPP
#define RUINS_OF_ELDREN_SCENE_HPP

#include "Player.hpp"

class Scene final {
public:
  bool initialize();
  void shutdown();

  void movePlayer(float directionX, float directionZ, float deltaTime);
  void render(int framebufferWidth, int framebufferHeight) const;
  int playerHealth() const;
  int playerMaximumHealth() const;

private:
  void drawGround() const;
  static void drawVillage();
  void drawPath() const;
  static void drawRuins();
  void drawTrees(float cameraX, float cameraZ) const;

  Player player_;
  unsigned int grassTexture_ = 0;
  unsigned int groundTexture_ = 0;
  unsigned int treeTexture_ = 0;
};

#endif
