#ifndef RUINS_OF_ELDREN_APPLICATION_HPP
#define RUINS_OF_ELDREN_APPLICATION_HPP

#include "Hud.hpp"
#include "Scene.hpp"

struct GLFWwindow;

class Application final {
public:
  Application() = default;
  ~Application();

  Application(const Application &) = delete;
  Application &operator=(const Application &) = delete;

  bool initialize();
  void run();

private:
  static void mouseRead(GLFWwindow *window, double mouseX, double mouseY);
  void processInput(float deltaTime);
  void render() const;

  GLFWwindow *window_ = nullptr;
  bool glfwInitialized_ = false;
  bool mouseInitialized_ = false;
  double lastMouseX_ = 0.0;
  double lastMouseY_ = 0.0;
  Scene scene_;
  Hud hud_;
};

#endif
