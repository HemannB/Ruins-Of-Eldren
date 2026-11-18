#pragma once
#include "Texture.hpp"

class World final {
public:
  World() = default;
  ~World();
  World(const World &) = delete;
  World &operator=(const World &) = delete;
  bool initialize();
  void shutdown();
  void render(float cameraX, float cameraZ) const;
  bool collides(float x, float z) const;

private:
  void drawGround(float cameraX, float cameraZ) const;
  void drawPath(float cameraZ) const;
  void drawTrees(float cameraX, float cameraZ) const;
  Texture grass_, ground_, trees_;
};
