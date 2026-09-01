#ifndef RUINS_OF_ELDREN_HUD_HPP
#define RUINS_OF_ELDREN_HUD_HPP

class Hud final {
public:
  void render(int framebufferWidth, int framebufferHeight, int health,
              int maximumHealth) const;
};

#endif

