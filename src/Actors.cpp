#include "Actors.hpp"
#include "Config.hpp"
#include <GL/glew.h>
#include <algorithm>
#include <cmath>
#include <string>
#include <vector>

bool Actors::initialize() {
  shutdown();
  const std::string root=std::string(RUINS_ASSET_DIRECTORY)+"/sprites/";
  bool ok = goblinIdle_.load(root+"goblin_idle.png") &&
    goblinWalk_.load(root+"goblin_walk.png") &&
    goblinAttack_.load(root+"goblin_attack.png") &&
    goblinDeath_.load(root+"goblin_death.png") &&
    npcIdle_.load(root+"npc_idle.png") &&
    npcWave_.load(root+"npc_wave.png") &&
    npcDrop_.load(root+"npc_drop.png") &&
    box_.load(root+"box.png",1,1,true) &&
    castle_.load(root+"castle.png",1,1) &&
    bossIdle_.load(root+"boss_idle.png") &&
    bossMove_.load(root+"boss_move.png") &&
    bossAttack_.load(root+"boss_attack.png");
  if (!ok) shutdown();
  return ok;
}
void Actors::shutdown() {
  bossIdle_.reset();bossMove_.reset();bossAttack_.reset();
  goblinIdle_.reset();goblinWalk_.reset();goblinAttack_.reset();goblinDeath_.reset();
  npcIdle_.reset();npcWave_.reset();npcDrop_.reset();box_.reset();castle_.reset();
}

void Actors::drawBillboard(float x,float z,float width,float height,float cx,float cz,
                            const SpriteAtlas& sprite,int frame,float y) const {
  float toX=cx-x,toZ=cz-z;
  float d=std::hypot(toX,toZ);
  if (d<.001F) return;
  float rightX=toZ/d,rightZ=-toX/d;
  const float hw=width*.5F;

  glPushMatrix();
  glTranslatef(x,0,z);

  float angle=std::atan2(rightZ,rightX)*180.0F/3.14159265358979323846F;
  glRotatef(-angle,0,1,0);
  glNormal3f(0, 0, 1);
  sprite.draw(-hw,y,hw,y+height,frame);
  glPopMatrix();
}

void Actors::render(float cx,float cz,const GamePlay& gameplay) const {
  struct Item {float x,z,width,height;const SpriteAtlas* atlas;int frame;float y = -0.97F;bool faceCamera = true;};
  std::vector<Item> items;
  for (const Enemy& g:gameplay.goblins) {
    const SpriteAtlas* a=&goblinIdle_;
    if (g.state==EnemyState::Chase) a=&goblinWalk_;
    else if (g.state==EnemyState::Attack) a=&goblinAttack_;
    else if (g.state==EnemyState::Dead) a=&goblinDeath_;
    items.push_back({g.x,g.z,1.60F,2.2F,a,g.animation.frame});
  }
  if (gameplay.boss.state != EnemyState::Dead) {
    const SpriteAtlas *atlas = &bossIdle_;
    if (gameplay.boss.state == EnemyState::Chase) atlas = &bossMove_;
    else if (gameplay.boss.state == EnemyState::Attack) atlas = &bossAttack_;
    items.push_back({gameplay.boss.x, gameplay.boss.z, Config::kBossWidth,
                     Config::kBossHeight, atlas, gameplay.boss.animation.frame, Config::kBossY});
  }
  const DeliveryNpc& n=gameplay.npc;
  if (n.state!=NpcState::Gone) {
    const SpriteAtlas* a=&npcIdle_;
    if (n.state==NpcState::Wave) a=&npcWave_;
    else if (n.state==NpcState::Drop) a=&npcDrop_;
    items.push_back({n.x,n.z,1.7F,2.35F,a,n.animation.frame});
  }
  if (n.boxPresent && !n.boxCollected)
    items.push_back({n.x,n.z,Config::kBoxWidth,Config::kBoxHeight,&box_,0});

  items.push_back({Config::kCastleX, Config::kCastleZ, Config::kCastleWidth,
                   Config::kCastleHeight, &castle_, 0, Config::kCastleY, false});

  std::sort(items.begin(),items.end(),[cx,cz](const Item& a,const Item& b){
    return std::hypot(a.x-cx,a.z-cz)>std::hypot(b.x-cx,b.z-cz);
  });
  glPushAttrib(GL_ENABLE_BIT|GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT|GL_CURRENT_BIT|
               GL_TEXTURE_BIT|GL_TRANSFORM_BIT);
  glDisable(GL_LIGHTING);
  glEnable(GL_TEXTURE_2D);glEnable(GL_BLEND);glEnable(GL_ALPHA_TEST);
  glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
  glAlphaFunc(GL_GREATER,0.06F);
  glDepthMask(GL_FALSE);glColor4fv(Config::kSpriteTint);
  for (const Item &i : items) {
    if (i.faceCamera) {
      drawBillboard(i.x, i.z, i.width, i.height, cx, cz, *i.atlas, i.frame, i.y);
    } else {
      glPushMatrix();
      glTranslatef(i.x, 0, i.z);
      glNormal3f(0, 0, 1);
      i.atlas->draw(-i.width * 0.5F, i.y, i.width * 0.5F, i.y + i.height, i.frame);
      glPopMatrix();
    }
  }
  glDepthMask(GL_TRUE);
  glBindTexture(GL_TEXTURE_2D,0);glPopAttrib();
}
