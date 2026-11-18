#include "Weapon.hpp"
#include "Config.hpp"
#include <GL/glew.h>
#include <algorithm>
#include <string>

bool Weapon::initialize() {
  shutdown();
  const std::string root=std::string(RUINS_ASSET_DIRECTORY)+"/sprites/";
  bool ok=fistsIdle_.load(root+"player_fists_idle.png") &&
    fistsLeft_.load(root+"player_fists_left.png",3,2) &&
    fistsRight_.load(root+"player_fists_right.png",3,2) &&
    swordIdle_.load(root+"player_sword_idle.png") &&
    swordAttack_.load(root+"player_sword_attack.png");
  if (!ok) shutdown();
  return ok;
}
void Weapon::shutdown() {fistsIdle_.reset();fistsLeft_.reset();fistsRight_.reset();swordIdle_.reset();swordAttack_.reset();reset();}
void Weapon::reset() {idleTime_=0;attackTime_=-1;swordEquipped_=false;nextLeft_=false;punchLeft_=false;impactPending_=false;impactIssued_=false;}
void Weapon::equipSword(bool value) {
  if (swordEquipped_==value) return;
  swordEquipped_=value;attackTime_=-1;idleTime_=0;impactPending_=false;
}
bool Weapon::startAttack() {
  if (attackTime_>=0.0F) return false;
  attackTime_=0.0F;impactIssued_=false;impactPending_=false;
  if (!swordEquipped_) {punchLeft_=nextLeft_;nextLeft_=!nextLeft_;}
  return true;
}
void Weapon::update(float dt) {
  dt=std::max(0.0F,dt);idleTime_+=dt;
  if (attackTime_<0) return;
  attackTime_+=dt;
  const float spf=swordEquipped_?.082F:.085F;
  const int hitFrame=swordEquipped_?5:3;
  if (!impactIssued_ && int(attackTime_/spf)>=hitFrame) {impactPending_=true;impactIssued_=true;}
  if (attackTime_ >= spf*(swordEquipped_?9:6)) attackTime_=-1;
}
bool Weapon::takeImpact() {bool r=impactPending_;impactPending_=false;return r;}
void Weapon::render(int w,int h) const {
  const SpriteAtlas* current=nullptr;
  int frame=0;
  if (attackTime_>=0) {
    if (swordEquipped_) {current=&swordAttack_;frame=std::clamp(int(attackTime_/.082F),0,8);}
    else {current=punchLeft_?&fistsLeft_:&fistsRight_;frame=std::clamp(int(attackTime_/.085F),0,5);}
  } else {
    current=swordEquipped_?&swordIdle_:&fistsIdle_;
    frame=int(idleTime_/.18F)%9;
  }

  const float aspect=swordEquipped_?394.0F/478.0F:358.0F/478.0F;
  const float drawH=float(h)*(swordEquipped_?1.20F:.73F);
  const float drawW=drawH/aspect;
  const float left=(w-drawW)*.5F, bottom=-drawH*.06F;
  glPushAttrib(GL_ENABLE_BIT|GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT|GL_TEXTURE_BIT|GL_CURRENT_BIT);
  glMatrixMode(GL_PROJECTION);glPushMatrix();glLoadIdentity();glOrtho(0,w,0,h,-1,1);
  glMatrixMode(GL_MODELVIEW);glPushMatrix();glLoadIdentity();
  glDisable(GL_LIGHTING);
  glDisable(GL_FOG);
  glDisable(GL_DEPTH_TEST);glDepthMask(GL_FALSE);
  glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
  glEnable(GL_TEXTURE_2D);glColor4f(1,1,1,1);
  current->draw(left,bottom,left+drawW,bottom+drawH,frame);
  glBindTexture(GL_TEXTURE_2D,0);glDepthMask(GL_TRUE);
  glPopMatrix();glMatrixMode(GL_PROJECTION);glPopMatrix();glMatrixMode(GL_MODELVIEW);glPopAttrib();
}
