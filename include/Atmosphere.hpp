#pragma once
#include "Config.hpp"
#include <array>

class Atmosphere final {
public:
  Atmosphere();
  void reset();
  void update(float deltaTime);
  void configure() const;
  void render(float cameraX, float cameraZ) const;

private:
  struct Particle { float x, y, z, radius; };
  std::array<Particle, Config::kFogParticleCount> particles_;
};
