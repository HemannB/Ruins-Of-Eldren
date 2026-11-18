#include "GameHooks.hpp"
#include "Scene.hpp"
#include <stdexcept>

namespace {
int starts = 0;
float elapsed = 0;
}

void onGameStarted(Scene &) { ++starts; }
void onGameUpdated(Scene &, float deltaTime) { elapsed += deltaTime; }
int main() {
  Scene scene;
  onGameStarted(scene);
  onGameUpdated(scene, 0.25F);
  if (starts != 1 || elapsed != 0.25F)
    throw std::runtime_error("Hooks nao substituidos");
}
