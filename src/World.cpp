#include "World.hpp"
#include "Config.hpp"
#include <GL/glew.h>
#include <array>
#include <algorithm>
#include <cmath>
#include <string>

namespace {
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
}

World::~World() { shutdown(); }

bool World::initialize() {
  shutdown();
  const std::string path = std::string(RUINS_ASSET_DIRECTORY);
  if (!grass_.load(path + "/textures/grass.png") ||
      !ground_.load(path + "/textures/ground.png") ||
      !trees_.load(path + "/textures/tree.png", false)) {
    shutdown();
    return false;
  }
  return true;
}

void World::shutdown() {
  grass_.reset();
  ground_.reset();
  trees_.reset();
}

bool World::collides(float x, float z) const {
  const int tileX = int(std::floor(x / Config::kForestTileSize));
  const int tileZ = int(std::floor(z / Config::kForestTileSize));
  for (int row = tileZ - 1; row <= tileZ + 1; ++row) {
    for (int column = tileX - 1; column <= tileX + 1; ++column) {
      for (const Tree &tree : kTrees) {
        const float treeX = tree.positionX + column * Config::kForestTileSize;
        const float treeZ = tree.positionZ + row * Config::kForestTileSize;
        if (x >= treeX - 0.5F && x <= treeX + 0.5F &&
            z >= treeZ - 0.5F && z <= treeZ + 0.5F)
          return true;
      }
    }
  }
  return false;
}

void World::render(float cameraX, float cameraZ) const {
  glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_COLOR_BUFFER_BIT |
               GL_TEXTURE_BIT);
  drawGround(cameraX, cameraZ);
  drawPath(cameraZ);
  drawTrees(cameraX, cameraZ);
  glPopAttrib();
}

void World::drawGround(float cameraX, float cameraZ) const {
  const float centerX = std::floor(cameraX / 16.0F) * 16.0F;
  const float centerZ = std::floor(cameraZ / 16.0F) * 16.0F;
  const float left = centerX - Config::kTerrainRadius;
  const float right = centerX + Config::kTerrainRadius;
  const float nearZ = centerZ + Config::kTerrainRadius;
  const float farZ = centerZ - Config::kTerrainRadius;
  glColor3f(1, 1, 1);
  glNormal3f(0, 1, 0);
  glEnable(GL_TEXTURE_2D);
  grass_.bind();
  glBegin(GL_QUADS);
  for (float z = farZ; z < nearZ; z += 16) {
    for (float x = left; x < right; x += 16) {
      glTexCoord2f(x / 4, z / 4); glVertex3f(x, -1, z);
      glTexCoord2f(x / 4, (z + 16) / 4); glVertex3f(x, -1, z + 16);
      glTexCoord2f((x + 16) / 4, (z + 16) / 4); glVertex3f(x + 16, -1, z + 16);
      glTexCoord2f((x + 16) / 4, z / 4); glVertex3f(x + 16, -1, z);
    }
  }
  glEnd();
  glBindTexture(GL_TEXTURE_2D, 0);
}

void World::drawPath(float cameraZ) const {
  const float centerZ = std::floor(cameraZ / 16.0F) * 16.0F;
  const float nearZ = centerZ + Config::kTerrainRadius;
  const float farZ = std::max(centerZ - Config::kTerrainRadius, Config::kCastleZ);
  if (nearZ <= farZ)
    return;
  glColor3f(1, 1, 1);
  glNormal3f(0, 1, 0);
  glEnable(GL_TEXTURE_2D);
  ground_.bind();
  glBegin(GL_QUADS);
  for (float z = farZ; z < nearZ; z += 8) {
    const float nextZ = std::min(z + 8, nearZ);
    glTexCoord2f(0, z / 4); glVertex3f(-3, -0.98F, z);
    glTexCoord2f(0, nextZ / 4); glVertex3f(-3, -0.98F, nextZ);
    glTexCoord2f(2, nextZ / 4); glVertex3f(3, -0.98F, nextZ);
    glTexCoord2f(2, z / 4); glVertex3f(3, -0.98F, z);
  }
  glEnd();
  glBindTexture(GL_TEXTURE_2D, 0);
}

void World::drawTrees(const float cameraX, const float cameraZ) const {
  glDisable(GL_LIGHTING);
  glColor4fv(Config::kTreeTint);
  glEnable(GL_TEXTURE_2D);
  glEnable(GL_BLEND);
  glEnable(GL_ALPHA_TEST);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
  glAlphaFunc(GL_GREATER, 0.1F);
  trees_.bind();

  const int tileX = int(std::floor(cameraX / Config::kForestTileSize));
  const int tileZ = int(std::floor(cameraZ / Config::kForestTileSize));
  for (int row = tileZ - 3; row <= tileZ + 3; ++row) {
    for (int column = tileX - 3; column <= tileX + 3; ++column) {
      for (const Tree &tree : kTrees) {
        const float x = tree.positionX + column * Config::kForestTileSize;
        const float z = tree.positionZ + row * Config::kForestTileSize;
        const float directionX = cameraX - x, directionZ = cameraZ - z;
        if (directionX * directionX + directionZ * directionZ > 240 * 240)
          continue;
        const float rotationY = std::atan2(directionX, directionZ) * Config::kRadiansToDegrees;
        const float halfWidth = tree.width / 2.0F;
        glPushMatrix();
        glTranslatef(x, -1.0F, z);
        glRotatef(rotationY, 0, 1, 0);
        glNormal3f(0, 0, 1);
        glBegin(GL_QUADS);
        glTexCoord2f(0, 0); glVertex3f(-halfWidth, 0, 0);
        glTexCoord2f(1, 0); glVertex3f(halfWidth, 0, 0);
        glTexCoord2f(1, 1); glVertex3f(halfWidth, tree.height, 0);
        glTexCoord2f(0, 1); glVertex3f(-halfWidth, tree.height, 0);
        glEnd();
        glPopMatrix();
      }
    }
  }

  glBindTexture(GL_TEXTURE_2D, 0);
  glDisable(GL_ALPHA_TEST);
  glDisable(GL_BLEND);
  glDisable(GL_TEXTURE_2D);
}
