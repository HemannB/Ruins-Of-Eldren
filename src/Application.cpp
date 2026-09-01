#include "Application.hpp"

#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include <iostream>

namespace {
constexpr int kWindowWidth = 1280;
constexpr int kWindowHeight = 720;
constexpr char kWindowTitle[] = "Ruins of Eldren";
} // namespace

Application::~Application() {
  if (window_ != nullptr) {
    glfwDestroyWindow(window_);
  }

  if (glfwInitialized_) {
    glfwTerminate();
  }
}

bool Application::initialize() {
  if (glfwInit() != GLFW_TRUE) {
    std::cerr << "Falha ao inicializar GLFW.\n";
    return false;
  }
  glfwInitialized_ = true;

  window_ = glfwCreateWindow(kWindowWidth, kWindowHeight, kWindowTitle, nullptr,
                             nullptr);
  if (window_ == nullptr) {
    std::cerr << "Falha ao criar a janela.\n";
    return false;
  }

  glfwMakeContextCurrent(window_);
  glfwSwapInterval(1);

  glewExperimental = GL_TRUE;
  if (glewInit() != GLEW_OK) {
    std::cerr << "Falha ao inicializar GLEW.\n";
    return false;
  }

  glEnable(GL_DEPTH_TEST);
  glClearColor(0.04F, 0.05F, 0.08F, 1.0F);
  return true;
}

void Application::run() {
  while (glfwWindowShouldClose(window_) == GLFW_FALSE) {
    processInput();
    render();

    glfwSwapBuffers(window_);
    glfwPollEvents();
  }
}

void Application::processInput() const {
  if (glfwGetKey(window_, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
    glfwSetWindowShouldClose(window_, GLFW_TRUE);
  }
}

void Application::render() const {
  int framebufferWidth = 0;
  int framebufferHeight = 0;
  glfwGetFramebufferSize(window_, &framebufferWidth, &framebufferHeight);

  glViewport(0, 0, framebufferWidth, framebufferHeight);
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  if (framebufferHeight > 0) {
    scene_.render(framebufferWidth, framebufferHeight);
  }
}
