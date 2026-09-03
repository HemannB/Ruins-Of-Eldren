#include "Scene.hpp"

#include <GL/glew.h>
#include <GL/glu.h>

namespace {
struct Color {
  GLubyte red;
  GLubyte green;
  GLubyte blue;
};

constexpr Color kGrassColor{54, 82, 48};
constexpr Color kPathColor{103, 91, 72};
constexpr Color kWoodColor{104, 66, 46};
constexpr Color kRoofColor{73, 48, 45};
constexpr Color kStoneColor{100, 105, 111};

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

void drawHouse(const float x, const float z) {
  glPushMatrix();
  {
    glTranslatef(x, 0.5F, z);
    drawBox(4.5F, 3.0F, 4.0F, kWoodColor);

    glTranslatef(0.0F, 2.25F, 0.0F);
    glRotatef(45.0F, 0.0F, 0.0F, 1.0F);
    drawBox(3.4F, 3.4F, 4.4F, kRoofColor);
  }
  glPopMatrix();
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
  gluLookAt(player_.positionX(), 7.0, player_.positionZ() + 11.0,
            player_.positionX(), 0.0, player_.positionZ() - 5.0, 0.0, 1.0, 0.0);

  drawGround();
  drawPath();
  drawVillage();
  drawRuins();
  player_.render();
}

int Scene::playerHealth() const { return player_.health(); }

int Scene::playerMaximumHealth() const { return player_.maximumHealth(); }

void Scene::drawGround() {
  setColor(kGrassColor);
  glBegin(GL_QUADS);
  {
    glVertex3f(-22.0F, -1.0F, 14.0F);
    glVertex3f(22.0F, -1.0F, 14.0F);
    glVertex3f(22.0F, -1.0F, -70.0F);
    glVertex3f(-22.0F, -1.0F, -70.0F);
  }
  glEnd();
}

void Scene::drawPath() {
  setColor(kPathColor);
  glBegin(GL_QUADS);
  {
    glVertex3f(-2.5F, -0.98F, 14.0F);
    glVertex3f(2.5F, -0.98F, 14.0F);
    glVertex3f(3.5F, -0.98F, -54.0F);
    glVertex3f(-3.5F, -0.98F, -54.0F);
  }
  glEnd();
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
