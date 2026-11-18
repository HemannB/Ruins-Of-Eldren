#pragma once
#include "Gameplay.hpp"
#include "SpriteAtlas.hpp"

class Actors final {
public:
  bool initialize();
  void shutdown();
  void render(float cameraX,float cameraZ,const GamePlay& gameplay) const;
private:
  SpriteAtlas goblinIdle_,goblinWalk_,goblinAttack_,goblinDeath_;
  SpriteAtlas bossIdle_, bossMove_, bossAttack_;
  SpriteAtlas npcIdle_,npcWave_,npcDrop_,box_,castle_;
  void drawBillboard(float x,float z,float width,float height,float cx,float cz,
                     const SpriteAtlas& sprite,int frame,float y = -0.97F) const;
};
