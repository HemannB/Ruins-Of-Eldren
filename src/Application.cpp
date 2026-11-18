#include "Application.hpp"
#include "Config.hpp"
#include "GameHooks.hpp"

#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include <iostream>

Application::~Application() {
  if (window_ != nullptr) {
    glfwMakeContextCurrent(window_);
    scene_.shutdown();
    glfwDestroyWindow(window_);
  }

  if (glfwInitialized_) {
    glfwTerminate();
  }
}

bool Application::initialize() {
  if (glfwInitialized_)
    return false;
  if (glfwInit() != GLFW_TRUE) {
    std::cerr << "Falha ao inicializar GLFW.\n";
    return false;
  }
  glfwInitialized_ = true;

  window_ = glfwCreateWindow(Config::kWindowWidth, Config::kWindowHeight,
                             Config::kWindowTitle, nullptr, nullptr);
  if (window_ == nullptr) {
    std::cerr << "Falha ao criar a janela.\n";
    return false;
  }

  glfwMakeContextCurrent(window_);
  glfwSwapInterval(1);
  glfwSetWindowUserPointer(window_, this);
  glfwSetInputMode(window_, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
  glfwSetCursorPosCallback(window_, mouseRead);
  glfwSetMouseButtonCallback(window_, [](GLFWwindow *window, int button,
                                         int action, int) {
    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS &&
        glfwGetWindowAttrib(window, GLFW_FOCUSED)) {
      auto *app = static_cast<Application *>(glfwGetWindowUserPointer(window));
      app->scene_.startAttack();
    }
  });
  glfwSetKeyCallback(window_, [](GLFWwindow *window,int key,int,int action,int) {
    if (action!=GLFW_PRESS) return;
    auto* app=static_cast<Application*>(glfwGetWindowUserPointer(window));
    if (key==GLFW_KEY_E) app->scene_.interact();
    if (key==GLFW_KEY_1) app->scene_.equipSlot(1);
    if (key==GLFW_KEY_2) app->scene_.equipSlot(2);
    if (key==GLFW_KEY_R) app->scene_.reset();
  });
  glfwSetWindowFocusCallback(window_, [](GLFWwindow *window, int) {
    auto *app = static_cast<Application *>(glfwGetWindowUserPointer(window));
    app->mouseInitialized_ = false;
  });

  glewExperimental = GL_TRUE;
  if (glewInit() != GLEW_OK) {
    std::cerr << "Falha ao inicializar GLEW.\n";
    return false;
  }

  glEnable(GL_DEPTH_TEST);
  glClearColor(0.04F, 0.05F, 0.08F, 1.0F);

  if (!scene_.initialize()) {
    scene_.shutdown();
    return false;
  }

  onGameStarted(scene_);
  return true;
}

void Application::run() {
  if (!window_)
    return;
  double previousTime = glfwGetTime();

  while (glfwWindowShouldClose(window_) == GLFW_FALSE) {
    const double currentTime = glfwGetTime();
    float deltaTime = static_cast<float>(currentTime - previousTime);
    previousTime = currentTime;

    if (deltaTime > Config::kMaximumDeltaTime) {
      deltaTime = Config::kMaximumDeltaTime;
    }

    processInput(deltaTime);
    scene_.update(deltaTime);
    onGameUpdated(scene_, deltaTime);
    render();

    glfwSwapBuffers(window_);
    glfwPollEvents();
  }
}

void Application::mouseRead(GLFWwindow *window, double mouseX, double mouseY) {
  auto *app = static_cast<Application *>(glfwGetWindowUserPointer(window));
  if (!glfwGetWindowAttrib(window, GLFW_FOCUSED)) {
    app->mouseInitialized_ = false;
    return;
  }

  if (!app->mouseInitialized_) {
    app->lastMouseX_ = mouseX;
    app->lastMouseY_ = mouseY;
    app->mouseInitialized_ = true;
    return;
  }
  const float deltaX = static_cast<float>(mouseX - app->lastMouseX_);
  const float deltaY = static_cast<float>(app->lastMouseY_ - mouseY);
  app->lastMouseX_ = mouseX;
  app->lastMouseY_ = mouseY;
  app->scene_.rotateCamera(deltaX, deltaY);
}

void Application::processInput(const float deltaTime) {
  if (!glfwGetWindowAttrib(window_, GLFW_FOCUSED))
    return;
  if (glfwGetKey(window_, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
    glfwSetWindowShouldClose(window_, GLFW_TRUE);
  }

  const bool running=glfwGetKey(window_,GLFW_KEY_LEFT_SHIFT)==GLFW_PRESS;
  const float directionX=float((glfwGetKey(window_,GLFW_KEY_D)==GLFW_PRESS)-
                               (glfwGetKey(window_,GLFW_KEY_A)==GLFW_PRESS));
  const float directionZ=float((glfwGetKey(window_,GLFW_KEY_S)==GLFW_PRESS)-
                               (glfwGetKey(window_,GLFW_KEY_W)==GLFW_PRESS));
  scene_.movePlayer(directionX,directionZ,deltaTime,running);
}

void Application::render() const {
  int framebufferWidth = 0;
  int framebufferHeight = 0;
  glfwGetFramebufferSize(window_, &framebufferWidth, &framebufferHeight);

  glViewport(0, 0, framebufferWidth, framebufferHeight);
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  if (framebufferWidth > 0 && framebufferHeight > 0) {
    scene_.render(framebufferWidth, framebufferHeight);
    hud_.render(framebufferWidth, framebufferHeight, scene_.player(),
                scene_.gameplay(), scene_.swordEquipped());
  }
}
