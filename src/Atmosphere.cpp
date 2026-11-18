#include "Atmosphere.hpp"
#include <GL/glew.h>
#include <algorithm>
#include <cmath>
#include <random>

Atmosphere::Atmosphere() { reset(); }

void Atmosphere::reset() {
  std::mt19937 generator(42);
  std::uniform_real_distribution<float> horizontal(-Config::kFogParticleRange,
                                                  Config::kFogParticleRange);
  std::uniform_real_distribution<float> height(-0.5F, 3.0F);
  std::uniform_real_distribution<float> radius(0.7F, 2.0F);
  for (Particle &particle : particles_)
    particle = {horizontal(generator), height(generator), horizontal(generator), radius(generator)};
}

void Atmosphere::update(float deltaTime) {
  for (Particle &particle : particles_) {
    particle.x += 0.35F * deltaTime;
    particle.z += 0.12F * deltaTime;
  }
}

void Atmosphere::configure() const {
  const GLfloat noAmbient[] = {0, 0, 0, 1};
  const GLfloat specular[] = {0.08F, 0.10F, 0.16F, 1};
  glEnable(GL_LIGHTING);
  glEnable(GL_LIGHT0);
  glEnable(GL_COLOR_MATERIAL);
  glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
  glLightModelfv(GL_LIGHT_MODEL_AMBIENT, Config::kMoonAmbient);
  glLightModeli(GL_LIGHT_MODEL_TWO_SIDE, GL_TRUE);
  glLightfv(GL_LIGHT0, GL_AMBIENT, noAmbient);
  glLightfv(GL_LIGHT0, GL_DIFFUSE, Config::kMoonDiffuse);
  glLightfv(GL_LIGHT0, GL_SPECULAR, Config::kMoonDiffuse);
  glLightfv(GL_LIGHT0, GL_POSITION, Config::kMoonDirection);
  glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, specular);
  glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 16);
  glEnable(GL_FOG);
  glFogi(GL_FOG_MODE, GL_EXP2);
  glFogfv(GL_FOG_COLOR, Config::kFogColor);
  glFogf(GL_FOG_DENSITY, Config::kFogDensity);
  glHint(GL_FOG_HINT, GL_NICEST);
}

void Atmosphere::render(float cameraX, float cameraZ) const {
  GLfloat view[16];
  glGetFloatv(GL_MODELVIEW_MATRIX, view);
  const float range = Config::kFogParticleRange;
  const auto wrap = [range](float value) {
    return value - std::floor((value + range) / (2 * range)) * (2 * range);
  };
  glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  glDisable(GL_LIGHTING);
  glDisable(GL_FOG);
  glDisable(GL_TEXTURE_2D);
  glDisable(GL_ALPHA_TEST);
  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
  glDepthMask(GL_FALSE);
  for (const Particle &particle : particles_) {
    const float dx = wrap(particle.x - cameraX), dz = wrap(particle.z - cameraZ);
    const float distance = std::hypot(dx, dz);
    const float opacity = Config::kFogParticleOpacity *
                          std::clamp(1 - distance / range, 0.0F, 1.0F);
    if (opacity <= 0)
      continue;
    const float x = cameraX + dx, z = cameraZ + dz;
    glBegin(GL_TRIANGLE_FAN);
    glColor4f(0.50F, 0.62F, 0.78F, opacity);
    glVertex3f(x, particle.y, z);
    glColor4f(0.50F, 0.62F, 0.78F, 0);
    for (int i = 0; i <= 16; ++i) {
      const float angle = i * 2 * 3.14159265F / 16;
      const float right = std::cos(angle) * particle.radius;
      const float up = std::sin(angle) * particle.radius;
      glVertex3f(x + view[0] * right + view[1] * up,
                 particle.y + view[4] * right + view[5] * up,
                 z + view[8] * right + view[9] * up);
    }
    glEnd();
  }
  glPopAttrib();
}
