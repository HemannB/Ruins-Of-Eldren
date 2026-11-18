#pragma once
#include "Texture.hpp"

class Sky final {
public:
  bool initialize();
  void shutdown();
  void render(float cameraX, float cameraZ) const;

private:
  Texture panorama_, moon_, stars_, clouds_;
};
