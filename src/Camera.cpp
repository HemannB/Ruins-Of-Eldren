#include "Camera.hpp"
#include "Config.hpp"
#include <GL/glew.h>
#include <GL/glu.h>
#include <algorithm>
#include <cmath>

void Camera::rotate(float mouseDeltaX, float mouseDeltaY) {
  yaw_ = std::remainder(yaw_ + mouseDeltaX * Config::kMouseSensitivity, 360.0F);
  pitch_ = std::clamp(pitch_ + mouseDeltaY * Config::kMouseSensitivity,
                      -Config::kCameraPitchLimit, Config::kCameraPitchLimit);
}

std::array<float, 2> Camera::movement(float right, float backward) const {
  const float diagonal = right != 0 && backward != 0 ? 0.70710678F : 1.0F;
  const float yaw = yaw_ / Config::kRadiansToDegrees;
  return {(-std::sin(yaw) * right - std::cos(yaw) * backward) * diagonal,
          (std::cos(yaw) * right - std::sin(yaw) * backward) * diagonal};
}

void Camera::apply(float x, float z, int width, int height) const {
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  gluPerspective(Config::kFieldOfView, static_cast<double>(width) / height,
                 Config::kNearPlane, Config::kFarPlane);
  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();
  const float yaw = yaw_ / Config::kRadiansToDegrees;
  const float pitch = pitch_ / Config::kRadiansToDegrees;
  gluLookAt(x, Config::kCameraHeight, z, x + std::cos(yaw) * std::cos(pitch),
            Config::kCameraHeight + std::sin(pitch),
            z + std::sin(yaw) * std::cos(pitch), 0, 1, 0);
}
