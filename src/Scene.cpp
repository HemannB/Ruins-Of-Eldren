#include "Scene.hpp"

#include <GL/glew.h>
#include <GL/glu.h>

#include <array>
#include <cmath>
#include <iostream>
#include <string>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#ifndef RUINS_ASSET_DIRECTORY
#define RUINS_ASSET_DIRECTORY "assets"
#endif

namespace {
struct Color {
  GLubyte red;
  GLubyte green;
  GLubyte blue;
};

constexpr Color kStoneColor{100, 105, 111};
constexpr float kRadiansToDegrees = 180.0F / 3.14159265F;

struct Tree {
  float positionX;
  float positionZ;
  float width;
  float height;
};

constexpr std::array<Tree, 12> kTrees{{
    {-11.0F, 7.0F, 4.0F, 6.0F},
    {10.0F, 5.0F, 4.5F, 6.75F},
    {-15.0F, -5.0F, 4.5F, 6.75F},
    {14.0F, -9.0F, 4.0F, 6.0F},
    {-11.0F, -18.0F, 5.0F, 7.5F},
    {12.0F, -22.0F, 4.5F, 6.75F},
    {-16.0F, -31.0F, 4.0F, 6.0F},
    {16.0F, -34.0F, 5.0F, 7.5F},
    {-10.0F, -43.0F, 4.5F, 6.75F},
    {11.0F, -46.0F, 4.0F, 6.0F},
    {-15.0F, -58.0F, 5.0F, 7.5F},
    {15.0F, -61.0F, 4.5F, 6.75F},
}};

bool loadTexture(unsigned int &texture, const std::string &filePath,
                 const bool repeat = true) {
  int width = 0;
  int height = 0;
  int channels = 0;

  stbi_set_flip_vertically_on_load(1);
  stbi_uc *data = stbi_load(filePath.c_str(), &width, &height, &channels, 0);
  if (data == nullptr) {
    std::cerr << "Falha ao carregar a textura: " << filePath << '\n';
    return false;
  }

  if (channels != 3 && channels != 4) {
    std::cerr << "Formato de textura nao suportado: " << filePath << '\n';
    stbi_image_free(data);
    return false;
  }

  const GLenum format = channels == 4 ? GL_RGBA : GL_RGB;

  glGenTextures(1, &texture);
  glBindTexture(GL_TEXTURE_2D, texture);
  glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
  glTexImage2D(GL_TEXTURE_2D, 0, static_cast<GLint>(format), width, height, 0,
               format, GL_UNSIGNED_BYTE, data);
  const GLint wrapMode = repeat ? GL_REPEAT : GL_CLAMP_TO_EDGE;
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrapMode);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wrapMode);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

  glBindTexture(GL_TEXTURE_2D, 0);
  stbi_image_free(data);
  return true;
}

void setColor(const Color color, const float brightness = 1.0F) {
  glColor3ub(static_cast<GLubyte>(color.red * brightness),
             static_cast<GLubyte>(color.green * brightness),
             static_cast<GLubyte>(color.blue * brightness));
}

void drawBox(const float width, const float height, const float depth,
             const Color color) {
  const float halfWidth = width / 2.0F;
  const float halfHeight = height / 2.0F;
  const float halfDepth = depth / 2.0F;

  glBegin(GL_QUADS);
  {
    setColor(color);
    glVertex3f(-halfWidth, -halfHeight, halfDepth);
    glVertex3f(halfWidth, -halfHeight, halfDepth);
    glVertex3f(halfWidth, halfHeight, halfDepth);
    glVertex3f(-halfWidth, halfHeight, halfDepth);

    setColor(color, 0.65F);
    glVertex3f(halfWidth, -halfHeight, -halfDepth);
    glVertex3f(-halfWidth, -halfHeight, -halfDepth);
    glVertex3f(-halfWidth, halfHeight, -halfDepth);
    glVertex3f(halfWidth, halfHeight, -halfDepth);

    setColor(color, 0.78F);
    glVertex3f(-halfWidth, -halfHeight, -halfDepth);
    glVertex3f(-halfWidth, -halfHeight, halfDepth);
    glVertex3f(-halfWidth, halfHeight, halfDepth);
    glVertex3f(-halfWidth, halfHeight, -halfDepth);

    setColor(color, 0.9F);
    glVertex3f(halfWidth, -halfHeight, halfDepth);
    glVertex3f(halfWidth, -halfHeight, -halfDepth);
    glVertex3f(halfWidth, halfHeight, -halfDepth);
    glVertex3f(halfWidth, halfHeight, halfDepth);

    setColor(color, 1.15F);
    glVertex3f(-halfWidth, halfHeight, halfDepth);
    glVertex3f(halfWidth, halfHeight, halfDepth);
    glVertex3f(halfWidth, halfHeight, -halfDepth);
    glVertex3f(-halfWidth, halfHeight, -halfDepth);

    setColor(color, 0.55F);
    glVertex3f(-halfWidth, -halfHeight, -halfDepth);
    glVertex3f(halfWidth, -halfHeight, -halfDepth);
    glVertex3f(halfWidth, -halfHeight, halfDepth);
    glVertex3f(-halfWidth, -halfHeight, halfDepth);
  }
  glEnd();
}

void drawStoneBlock(const float x, const float y, const float z,
                    const float width, const float height, const float depth) {
  glPushMatrix();
  {
    glTranslatef(x, y, z);
    drawBox(width, height, depth, kStoneColor);
  }
  glPopMatrix();
}
} // namespace

bool Scene::initialize() {
  const std::string textureDirectory =
      std::string{RUINS_ASSET_DIRECTORY} + "/textures/";

  if (!loadTexture(grassTexture_, textureDirectory + "grass.png") ||
      !loadTexture(groundTexture_, textureDirectory + "ground.png") ||
      !loadTexture(treeTexture_, textureDirectory + "tree.png", false)) {
    shutdown();
    return false;
  }

  return true;
}

void Scene::shutdown() {
  if (grassTexture_ != 0) {
    glDeleteTextures(1, &grassTexture_);
    grassTexture_ = 0;
  }

  if (groundTexture_ != 0) {
    glDeleteTextures(1, &groundTexture_);
    groundTexture_ = 0;
  }

  if (treeTexture_ != 0) {
    glDeleteTextures(1, &treeTexture_);
    treeTexture_ = 0;
  }
}

void Scene::movePlayer(const float directionX, const float directionZ,
                       const float deltaTime) {
  player_.move(directionX, directionZ, deltaTime);
}

void Scene::render(const int framebufferWidth,
                   const int framebufferHeight) const {
  const double aspectRatio = static_cast<double>(framebufferWidth) /
                             static_cast<double>(framebufferHeight);

  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  gluPerspective(55.0, aspectRatio, 0.1, 200.0);

  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();
  const float cameraX = player_.positionX();
  const float cameraZ = player_.positionZ() + 11.0F;
  gluLookAt(cameraX, 7.0, cameraZ,
            player_.positionX(), 0.0, player_.positionZ() - 5.0, 0.0, 1.0, 0.0);

  drawGround();
  drawPath();
  drawVillage();
  drawRuins();
  player_.render();
  drawTrees(cameraX, cameraZ);
}

int Scene::playerHealth() const { return player_.health(); }

int Scene::playerMaximumHealth() const { return player_.maximumHealth(); }

void Scene::drawGround() const {
  glColor3ub(255, 255, 255);
  glEnable(GL_TEXTURE_2D);
  glBindTexture(GL_TEXTURE_2D, grassTexture_);

  glBegin(GL_QUADS);
  {
    glTexCoord2f(0.0F, 0.0F);
    glVertex3f(-22.0F, -1.0F, 14.0F);
    glTexCoord2f(11.0F, 0.0F);
    glVertex3f(22.0F, -1.0F, 14.0F);
    glTexCoord2f(11.0F, 21.0F);
    glVertex3f(22.0F, -1.0F, -70.0F);
    glTexCoord2f(0.0F, 21.0F);
    glVertex3f(-22.0F, -1.0F, -70.0F);
  }
  glEnd();

  glBindTexture(GL_TEXTURE_2D, 0);
  glDisable(GL_TEXTURE_2D);
}

void Scene::drawPath() const {
  glColor3ub(255, 255, 255);
  glEnable(GL_TEXTURE_2D);
  glBindTexture(GL_TEXTURE_2D, groundTexture_);

  glBegin(GL_QUADS);
  {
    glTexCoord2f(0.0F, 0.0F);
    glVertex3f(-2.5F, -0.98F, 14.0F);
    glTexCoord2f(2.0F, 0.0F);
    glVertex3f(2.5F, -0.98F, 14.0F);
    glTexCoord2f(2.0F, 17.0F);
    glVertex3f(3.5F, -0.98F, -54.0F);
    glTexCoord2f(0.0F, 17.0F);
    glVertex3f(-3.5F, -0.98F, -54.0F);
  }
  glEnd();

  glBindTexture(GL_TEXTURE_2D, 0);
  glDisable(GL_TEXTURE_2D);
}

void Scene::drawTrees(const float cameraX, const float cameraZ) const {
  glColor3ub(255, 255, 255);
  glEnable(GL_TEXTURE_2D);
  glEnable(GL_BLEND);
  glEnable(GL_ALPHA_TEST);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
  glAlphaFunc(GL_GREATER, 0.1F);
  glBindTexture(GL_TEXTURE_2D, treeTexture_);

  for (const Tree &tree : kTrees) {
    const float directionX = cameraX - tree.positionX;
    const float directionZ = cameraZ - tree.positionZ;
    const float rotationY =
        std::atan2(directionX, directionZ) * kRadiansToDegrees;
    const float halfWidth = tree.width / 2.0F;

    glPushMatrix();
    {
      glTranslatef(tree.positionX, -1.0F, tree.positionZ);
      glRotatef(rotationY, 0.0F, 1.0F, 0.0F);

      glBegin(GL_QUADS);
      {
        glTexCoord2f(0.0F, 0.0F);
        glVertex3f(-halfWidth, 0.0F, 0.0F);
        glTexCoord2f(1.0F, 0.0F);
        glVertex3f(halfWidth, 0.0F, 0.0F);
        glTexCoord2f(1.0F, 1.0F);
        glVertex3f(halfWidth, tree.height, 0.0F);
        glTexCoord2f(0.0F, 1.0F);
        glVertex3f(-halfWidth, tree.height, 0.0F);
      }
      glEnd();
    }
    glPopMatrix();
  }

  glBindTexture(GL_TEXTURE_2D, 0);
  glDisable(GL_ALPHA_TEST);
  glDisable(GL_BLEND);
  glDisable(GL_TEXTURE_2D);
}

void Scene::drawVillage() {
  //   drawHouse(-6.0F, 2.0F);
  //   drawHouse(6.0F, -3.0F);
  //   drawHouse(-7.5F, -9.0F);

  drawStoneBlock(0.0F, -0.2F, 4.0F, 1.6F, 1.6F, 1.6F);
}

void Scene::drawRuins() {
  //   drawStoneBlock(-6.0F, 2.0F, -52.0F, 3.5F, 6.0F, 3.5F);
  //   drawStoneBlock(6.0F, 2.0F, -52.0F, 3.5F, 6.0F, 3.5F);
  //   drawStoneBlock(0.0F, 0.5F, -59.0F, 16.0F, 3.0F, 2.0F);

  //   drawStoneBlock(-2.5F, 2.5F, -55.0F, 1.3F, 7.0F, 1.3F);
  //   drawStoneBlock(2.5F, 2.5F, -55.0F, 1.3F, 7.0F, 1.3F);
  //   drawStoneBlock(0.0F, 5.5F, -55.0F, 6.3F, 1.2F, 1.3F);
}
