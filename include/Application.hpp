#ifndef RUINS_OF_ELDREN_APPLICATION_HPP
#define RUINS_OF_ELDREN_APPLICATION_HPP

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
  void processInput(float deltaTime);
  void render() const;

  GLFWwindow *window_ = nullptr;
  bool glfwInitialized_ = false;
  Scene scene_;
};

#endif
