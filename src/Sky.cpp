#include "Sky.hpp"
#include "Config.hpp"
#include <GL/glew.h>
#include <string>
#include <cmath>

bool Sky::initialize() {
  shutdown();
  const std::string path = std::string(RUINS_ASSET_DIRECTORY) + "/textures/";
  if (!panorama_.load(path + "night_skybox.png", false) ||
      !moon_.load(path + "fullmoon.png", false) ||
      !stars_.load(path + "stars.png", false) ||
      !clouds_.load(path + "night_clouds.png", false)) {
    shutdown();
    return false;
  }
  return true;
}
void Sky::shutdown() {
  panorama_.reset();
  moon_.reset();
  stars_.reset();
  clouds_.reset();
}
void Sky::render(const float cameraX, const float cameraZ) const {
  glPushAttrib(GL_ENABLE_BIT | GL_DEPTH_BUFFER_BIT | GL_CURRENT_BIT |
               GL_COLOR_BUFFER_BIT | GL_TEXTURE_BIT);
  glDisable(GL_LIGHTING);
  glDisable(GL_FOG);
  glDisable(GL_DEPTH_TEST);
  glDepthMask(GL_FALSE);
  glPushMatrix();
  glTranslatef(cameraX, Config::kCameraHeight, cameraZ);

  constexpr float kSize = 100.0F;
  constexpr float kBottom = -20.0F;
  constexpr float kTop = 100.0F;

  constexpr float corners[5][2] = {{-kSize, -kSize},
                                   {kSize, -kSize},
                                   {kSize, kSize},
                                   {-kSize, kSize},
                                   {-kSize, -kSize}};

  glEnable(GL_TEXTURE_2D);
  panorama_.bind();
  glColor3ub(255, 255, 255);
  glBegin(GL_QUADS);
  for (int face = 0; face < 4; ++face) {
    const float u0 = face / 4.0F;
    const float u1 = (face + 1) / 4.0F;
    glTexCoord2f(u0, 0.0F);
    glVertex3f(corners[face][0], kBottom, corners[face][1]);
    glTexCoord2f(u1, 0.0F);
    glVertex3f(corners[face + 1][0], kBottom, corners[face + 1][1]);
    glTexCoord2f(u1, 1.0F);
    glVertex3f(corners[face + 1][0], kTop, corners[face + 1][1]);
    glTexCoord2f(u0, 1.0F);
    glVertex3f(corners[face][0], kTop, corners[face][1]);
  }
  glEnd();

  glDisable(GL_TEXTURE_2D);
  glBegin(GL_QUADS);
  glColor3ub(1, 17, 43);
  glVertex3f(-kSize, kTop, -kSize);
  glVertex3f(kSize, kTop, -kSize);
  glVertex3f(kSize, kTop, kSize);
  glVertex3f(-kSize, kTop, kSize);
  glColor3ub(0, 30, 48);
  glVertex3f(-kSize, kBottom, -kSize);
  glVertex3f(kSize, kBottom, -kSize);
  glVertex3f(kSize, kBottom, kSize);
  glVertex3f(-kSize, kBottom, kSize);
  glEnd();

  const auto drawBand = [&](const Texture &texture, float bottom, float top,
                            float v0, float v1, float opacity) {
    glEnable(GL_TEXTURE_2D);
    texture.bind();
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(1, 1, 1, opacity);
    glBegin(GL_QUADS);
    for (int face = 0; face < 4; ++face) {
      glTexCoord2f(0, v0);
      glVertex3f(corners[face][0], bottom, corners[face][1]);
      glTexCoord2f(1, v0);
      glVertex3f(corners[face + 1][0], bottom, corners[face + 1][1]);
      glTexCoord2f(1, v1);
      glVertex3f(corners[face + 1][0], top, corners[face + 1][1]);
      glTexCoord2f(0, v1);
      glVertex3f(corners[face][0], top, corners[face][1]);
    }
    glEnd();
  };
  drawBand(stars_, 10.0F, 100.0F, 0, 1, 0.8F);

  glBegin(GL_QUADS);
  glTexCoord2f(0, 0);
  glVertex3f(-kSize, kTop, -kSize);
  glTexCoord2f(1, 0);
  glVertex3f(kSize, kTop, -kSize);
  glTexCoord2f(1, 1);
  glVertex3f(kSize, kTop, kSize);
  glTexCoord2f(0, 1);
  glVertex3f(-kSize, kTop, kSize);
  glEnd();

  constexpr float kMoonX = -32.0F;
  constexpr float kMoonY = 11.0F;
  constexpr float kMoonZ = -90.0F;
  constexpr float kMoonWidth = 30.0F;
  constexpr float kMoonHeight = kMoonWidth * 940.0F / 1673.0F;
  glDisable(GL_TEXTURE_2D);
  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE);
  glBegin(GL_TRIANGLE_FAN);
  glColor4f(0.55F, 0.70F, 1.0F, 0.22F);
  glVertex3f(kMoonX + kMoonWidth / 2, kMoonY + kMoonHeight / 2, kMoonZ - 0.1F);
  glColor4f(0.55F, 0.70F, 1.0F, 0);
  for (int i = 0; i <= 32; ++i) {
    const float angle = i * 2 * 3.14159265F / 32;
    glVertex3f(kMoonX + kMoonWidth / 2 + std::cos(angle) * 18,
               kMoonY + kMoonHeight / 2 + std::sin(angle) * 18, kMoonZ - 0.1F);
  }
  glEnd();
  glEnable(GL_TEXTURE_2D);
  moon_.bind();
  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
  glColor3ub(255, 255, 255);
  glBegin(GL_QUADS);
  glTexCoord2f(0.0F, 0.0F);
  glVertex3f(kMoonX, kMoonY, kMoonZ);
  glTexCoord2f(1.0F, 0.0F);
  glVertex3f(kMoonX + kMoonWidth, kMoonY, kMoonZ);
  glTexCoord2f(1.0F, 1.0F);
  glVertex3f(kMoonX + kMoonWidth, kMoonY + kMoonHeight, kMoonZ);
  glTexCoord2f(0.0F, 1.0F);
  glVertex3f(kMoonX, kMoonY + kMoonHeight, kMoonZ);
  glEnd();

  drawBand(clouds_, 13.0F, 36.0F, 0.66F, 1.0F, 0.85F);
  glColor4f(1, 1, 1, 1);
  glDisable(GL_BLEND);
  glBindTexture(GL_TEXTURE_2D, 0);
  glDisable(GL_TEXTURE_2D);
  glPopMatrix();
  glDepthMask(GL_TRUE);
  glEnable(GL_DEPTH_TEST);
  glPopAttrib();
}
