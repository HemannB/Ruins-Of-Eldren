#pragma once
#include "SpriteAtlas.hpp"

class Weapon final {
public:
  bool initialize();
  void shutdown();
  void reset();
  void equipSword(bool equipped);
  bool swordEquipped() const {return swordEquipped_;}
  bool isAttacking() const {return attackTime_>=0.0F;}
  bool startAttack();
  void update(float dt);
  bool takeImpact();
  void render(int width,int height) const;
private:
  SpriteAtlas fistsIdle_,fistsLeft_,fistsRight_,swordIdle_,swordAttack_;
  float idleTime_=0.0F,attackTime_=-1.0F;
  bool swordEquipped_=false,nextLeft_=false,punchLeft_=false;
  bool impactPending_=false,impactIssued_=false;
};
