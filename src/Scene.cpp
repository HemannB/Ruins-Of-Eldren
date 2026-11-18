#include "Scene.hpp"
#include "Config.hpp"
#include <GL/glew.h>
#include <GL/glu.h>
#include <algorithm>
#include <vector>

bool Scene::initialize() {
  shutdown();
  if (!world_.initialize() || !sky_.initialize() ||
      !actors_.initialize() || !weapon_.initialize()) {
    shutdown();return false;
  }
  reset();
  return true;
}
void Scene::shutdown() {
  weapon_.shutdown();actors_.shutdown();sky_.shutdown();world_.shutdown();
}
void Scene::reset() {
  player_.reset();
  camera_ = Camera{};
  gameplay_.reset();
  weapon_.reset();
  atmosphere_.reset();
  sprinting_=false;
}
void Scene::movePlayer(float dx,float dz,float dt,bool sprint) {
  if (gameplay_.finished()) return;
  auto direction=camera_.movement(dx,dz);
  sprinting_=sprint && player_.stamina()>0 && (dx!=0 || dz!=0);
  const float mult=sprinting_?Config::kRunMultiplier:1.0F;
  const float previousX = player_.positionX();
  const float previousZ = player_.positionZ();
  player_.move(direction[0]*mult,direction[1]*mult,dt);
  const float x = player_.positionX(), z = player_.positionZ();
  if (world_.collides(x, z) || gameplay_.collides(x, z)) {
    player_.setPosition(previousX, previousZ);
    sprinting_ = false;
  }
}
void Scene::rotateCamera(float dx,float dy) {
  if (!gameplay_.finished()) camera_.rotate(dx,dy);
}
void Scene::startAttack() {
  if (gameplay_.finished()) return;
  if (weapon_.isAttacking()) return;
  if (!player_.spendStamina(weapon_.swordEquipped()?20.0F:12.0F)) return;
  weapon_.startAttack();
}
void Scene::equipSlot(int slot) {
  if (gameplay_.finished()) return;
  if (slot == 1) weapon_.equipSword(false);
  if (slot == 2 && gameplay_.hasSword) weapon_.equipSword(true);
}
void Scene::interact() {gameplay_.interact(player_.positionX(),player_.positionZ());}
void Scene::update(float dt) {
  if (gameplay_.finished()) return;
  atmosphere_.update(dt);
  weapon_.update(dt);
  if (weapon_.takeImpact())
    gameplay_.applyMelee(player_.positionX(),player_.positionZ(),camera_.yaw(),weapon_.swordEquipped());
  if (gameplay_.finished()) return;
  gameplay_.update(dt,player_);
  player_.recoverStamina(dt,sprinting_);
  sprinting_=false;
}

namespace {
void rect(float l,float b,float r,float t) {
  glBegin(GL_QUADS);glVertex2f(l,b);glVertex2f(r,b);
  glVertex2f(r,t);glVertex2f(l,t);glEnd();
}
}
void Scene::drawEnemyHealthBars(int width, int height) const {
  GLdouble model[16], projection[16];
  GLint viewport[4];
  glGetDoublev(GL_MODELVIEW_MATRIX, model);
  glGetDoublev(GL_PROJECTION_MATRIX, projection);
  glGetIntegerv(GL_VIEWPORT, viewport);

  struct HealthBar { float x, y, ratio; };
  std::vector<HealthBar> bars;
  const auto addBar = [&](const Enemy &enemy, float heightAboveGround) {
    if (enemy.state == EnemyState::Dead) return;
    GLdouble x, y, z;
    if (gluProject(enemy.x, heightAboveGround, enemy.z, model, projection, viewport,
                   &x, &y, &z) == GL_TRUE &&
        z >= 0 && z <= 1 && x > 0 && x < width && y > 0 && y < height) {
      bars.push_back({float(x), float(y),
                      std::clamp(enemy.hp / enemy.maximumHp, 0.0F, 1.0F)});
    }
  };
  for (const Enemy &enemy : gameplay_.goblins) addBar(enemy, 1.50F);
  addBar(gameplay_.boss, Config::kBossY + Config::kBossHeight * 0.8F);

  glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_COLOR_BUFFER_BIT |
               GL_DEPTH_BUFFER_BIT);
  glMatrixMode(GL_PROJECTION);
  glPushMatrix();
  glLoadIdentity();
  glOrtho(0, width, 0, height, -1, 1);
  glMatrixMode(GL_MODELVIEW);
  glPushMatrix();
  glLoadIdentity();
  glDisable(GL_DEPTH_TEST);
  glDepthMask(GL_FALSE);
  glDisable(GL_TEXTURE_2D);
  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
  for (const HealthBar &bar : bars) {
    glColor4f(0.05F, 0.05F, 0.05F, 0.85F);
    rect(bar.x - 40, bar.y, bar.x + 40, bar.y + 8);
    glColor3f(0.80F, 0.15F, 0.14F);
    rect(bar.x - 38, bar.y + 2,
         bar.x - 38 + 76 * bar.ratio, bar.y + 6);
  }
  glPopMatrix();
  glMatrixMode(GL_PROJECTION);
  glPopMatrix();
  glMatrixMode(GL_MODELVIEW);
  glPopAttrib();
}

void Scene::render(int width,int height) const {
  if (width<=0 || height<=0 || gameplay_.finished()) return;
  const float x=player_.positionX(),z=player_.positionZ();
  camera_.apply(x,z,width,height);
  sky_.render(x,z);
  glPushAttrib(GL_ENABLE_BIT | GL_LIGHTING_BIT | GL_FOG_BIT | GL_CURRENT_BIT);
  atmosphere_.configure();
  world_.render(x,z);
  actors_.render(x,z,gameplay_);
  atmosphere_.render(x,z);
  glPopAttrib();
  drawEnemyHealthBars(width,height);
  weapon_.render(width,height);
}
