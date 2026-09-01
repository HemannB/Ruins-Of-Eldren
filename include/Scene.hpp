#ifndef RUINS_OF_ELDREN_SCENE_HPP
#define RUINS_OF_ELDREN_SCENE_HPP

class Scene final {
public:
  void render(int framebufferWidth, int framebufferHeight) const;

private:
  static void drawGround();
  static void drawVillage();
  static void drawPath();
  static void drawRuins();
};

#endif

