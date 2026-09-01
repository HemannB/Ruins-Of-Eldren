#include "Hud.hpp"

#include <GL/glew.h>

#include <algorithm>

namespace {
constexpr float kBarX = 24.0F;
constexpr float kBarY = 24.0F;
constexpr float kBarWidth = 220.0F;
constexpr float kBarHeight = 22.0F;
constexpr float kPadding = 4.0F;

void drawRectangle(const float left, const float bottom, const float right,
                   const float top) {
  glBegin(GL_QUADS);
  {
    glVertex2f(left, bottom);
    glVertex2f(right, bottom);
    glVertex2f(right, top);
    glVertex2f(left, top);
  }
  glEnd();
}
} // namespace

void Hud::render(const int framebufferWidth, const int framebufferHeight,
                 const int health, const int maximumHealth) const {
  const float healthRatio =
      maximumHealth > 0
          ? std::clamp(static_cast<float>(health) /
                           static_cast<float>(maximumHealth),
                       0.0F, 1.0F)
          : 0.0F;

  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  glOrtho(0.0, static_cast<double>(framebufferWidth), 0.0,
          static_cast<double>(framebufferHeight), -1.0, 1.0);

  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();

  glDisable(GL_DEPTH_TEST);
  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

  glColor4ub(12, 14, 18, 210);
  drawRectangle(kBarX - kPadding, kBarY - kPadding,
                kBarX + kBarWidth + kPadding,
                kBarY + kBarHeight + kPadding);

  glColor3ub(52, 18, 20);
  drawRectangle(kBarX, kBarY, kBarX + kBarWidth, kBarY + kBarHeight);

  glColor3ub(176, 38, 46);
  drawRectangle(kBarX, kBarY, kBarX + kBarWidth * healthRatio,
                kBarY + kBarHeight);

  glColor3ub(222, 205, 166);
  glLineWidth(2.0F);
  glBegin(GL_LINE_LOOP);
  {
    glVertex2f(kBarX, kBarY);
    glVertex2f(kBarX + kBarWidth, kBarY);
    glVertex2f(kBarX + kBarWidth, kBarY + kBarHeight);
    glVertex2f(kBarX, kBarY + kBarHeight);
  }
  glEnd();

  glDisable(GL_BLEND);
  glEnable(GL_DEPTH_TEST);
}
