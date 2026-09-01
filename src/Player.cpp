#include "Player.hpp"

#include <GL/glew.h>

#include <algorithm>

namespace {
constexpr float kMovementSpeed = 8.0F;
constexpr float kDiagonalMovementScale = 0.7071F;
constexpr float kMinimumX = -20.0F;
constexpr float kMaximumX = 20.0F;
constexpr float kMinimumZ = -68.0F;
constexpr float kMaximumZ = 12.0F;
} // namespace

void Player::move(float directionX, float directionZ, const float deltaTime) {
  if (directionX != 0.0F && directionZ != 0.0F) {
    directionX *= kDiagonalMovementScale;
    directionZ *= kDiagonalMovementScale;
  }

  positionX_ += directionX * kMovementSpeed * deltaTime;
  positionZ_ += directionZ * kMovementSpeed * deltaTime;

  positionX_ = std::clamp(positionX_, kMinimumX, kMaximumX);
  positionZ_ = std::clamp(positionZ_, kMinimumZ, kMaximumZ);
}

void Player::render() const {
  glPushMatrix();
  {
    glTranslatef(positionX_, 0.0F, positionZ_);

    glBegin(GL_QUADS);
    {
      glColor3ub(74, 112, 168);
      glVertex3f(-1.0F, -1.0F, 1.0F);
      glVertex3f(1.0F, -1.0F, 1.0F);
      glVertex3f(1.0F, 1.0F, 1.0F);
      glVertex3f(-1.0F, 1.0F, 1.0F);

      glColor3ub(43, 66, 102);
      glVertex3f(1.0F, -1.0F, -1.0F);
      glVertex3f(-1.0F, -1.0F, -1.0F);
      glVertex3f(-1.0F, 1.0F, -1.0F);
      glVertex3f(1.0F, 1.0F, -1.0F);

      glColor3ub(57, 87, 132);
      glVertex3f(-1.0F, -1.0F, -1.0F);
      glVertex3f(-1.0F, -1.0F, 1.0F);
      glVertex3f(-1.0F, 1.0F, 1.0F);
      glVertex3f(-1.0F, 1.0F, -1.0F);

      glColor3ub(88, 132, 194);
      glVertex3f(1.0F, -1.0F, 1.0F);
      glVertex3f(1.0F, -1.0F, -1.0F);
      glVertex3f(1.0F, 1.0F, -1.0F);
      glVertex3f(1.0F, 1.0F, 1.0F);

      glColor3ub(108, 151, 211);
      glVertex3f(-1.0F, 1.0F, 1.0F);
      glVertex3f(1.0F, 1.0F, 1.0F);
      glVertex3f(1.0F, 1.0F, -1.0F);
      glVertex3f(-1.0F, 1.0F, -1.0F);

      glColor3ub(34, 52, 80);
      glVertex3f(-1.0F, -1.0F, -1.0F);
      glVertex3f(1.0F, -1.0F, -1.0F);
      glVertex3f(1.0F, -1.0F, 1.0F);
      glVertex3f(-1.0F, -1.0F, 1.0F);
    }
    glEnd();
  }
  glPopMatrix();
}

float Player::positionX() const { return positionX_; }

float Player::positionZ() const { return positionZ_; }

int Player::health() const { return health_; }

int Player::maximumHealth() const { return kMaximumHealth; }
