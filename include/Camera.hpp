#pragma once
#include <array>

class Camera final {
public:
  void rotate(float mouseDeltaX, float mouseDeltaY);
  std::array<float, 2> movement(float right, float backward) const;
  void apply(float x, float z, int width, int height) const;
  float yaw() const { return yaw_; }

private:
  float yaw_ = -90.0F;
  float pitch_ = 0.0F;
};
