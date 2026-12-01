#include "Gameplay.hpp"
#include "Player.hpp"
#include "Config.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>

namespace {
constexpr float kPi = 3.14159265358979323846F;
float distance2d(float x, float z, float xx, float zz) {
  return std::hypot(x - xx, z - zz);
}
}

bool AnimationClock::advance(float dt, float secondsPerFrame, int count, bool repeat) {
  elapsed += std::max(0.0F, dt);
  while (elapsed >= secondsPerFrame) {
    elapsed -= secondsPerFrame;
    if (frame + 1 >= count) {
      if (!repeat) { frame = count - 1; return true; }
      frame = 0;
    } else ++frame;
  }
  return false;
}

void Enemy::change(EnemyState next) {
  if (next == state) return;
  state = next;
  animation.reset();
  hitDone = false;
  if (next == EnemyState::Dead) deathFinished = false;
}

void Enemy::takeDamage(float damage) {
  if (state == EnemyState::Dead) return;
  hp = std::max(0.0F, hp - damage);
  if (hp <= 0.0F) change(EnemyState::Dead);
  else if (state == EnemyState::Idle) change(EnemyState::Chase);
}

void Enemy::update(float dt, Player &player) {
  if (player.isDead()) return;
  if (state == EnemyState::Dead) {
    if (!deathFinished) {
      deathFinished = animation.advance(dt, .16F, 9, false);
      if (deathFinished) animation.frame = 8;
    }
    return;
  }
  attackCooldown = std::max(0.0F, attackCooldown - dt);
  const float distance = distance2d(x,z,player.positionX(),player.positionZ());
  switch (state) {
  case EnemyState::Idle:
    animation.advance(dt, idleFrameTime, 9, true);
    if (distance <= detectionRange && player.health() > 0) change(EnemyState::Chase);
    break;
  case EnemyState::Chase:
    if (distance >= detectionRange + 8.5F || player.health() <= 0) {change(EnemyState::Idle);break;}
    if (distance <= attackRange && attackCooldown <= 0.0F) { change(EnemyState::Attack); break; }
    if (distance > attackRange) {
      float move = std::min(distance - attackRange, moveSpeed * dt);
      x += (player.positionX()-x)/distance * move;
      z += (player.positionZ()-z)/distance * move;
    }
    animation.advance(dt,moveFrameTime,9,true);
    break;
  case EnemyState::Attack: {
    bool ended = animation.advance(dt,attackFrameTime,9,false);
    if (!hitDone && animation.frame >= 5) {
      hitDone = true;
      if (distance2d(x,z,player.positionX(),player.positionZ()) <= attackRange + 0.35F)
        player.takeDamage(damage);
    }
    if (ended) {attackCooldown=1.25F;change(EnemyState::Chase);}
    break;
  }
  case EnemyState::Dead: break;
  }
}

void DeliveryNpc::update(float dt, float px, float pz) {
  const float d = distance2d(px,pz,x,z);
  switch (state) {
  case NpcState::Idle:
    animation.advance(dt,.20F,9,true);
    if (d <= 6.0F) {state=NpcState::Wave;animation.reset();}
    break;
  case NpcState::Wave:
    animation.advance(dt,.145F,9,true);
    if (d <= 2.5F) {state=NpcState::Drop;animation.reset();}
    break;
  case NpcState::Drop:
    if (animation.advance(dt,.16F,9,false)) {
      boxPresent=true;
      state=NpcState::Gone;
    }
    break;
  case NpcState::Gone: break;
  }
}

void GamePlay::reset() {
  goblins.clear();
  for (const auto& placement : std::array<std::array<float,2>,3>{{
           {{Config::kCastleX - 2.0F, Config::kCastleZ + 40.0F}},
           {{Config::kCastleX + 2.0F, Config::kCastleZ + 29.0F}},
           {{Config::kCastleX - 2.0F, Config::kCastleZ + 20.0F}}
       }}) {
    Enemy g;
    g.x=placement[0];g.z=placement[1];
    goblins.push_back(g);
  }
  boss = Enemy{};
  boss.x = Config::kBossX;
  boss.z = Config::kBossZ;
  boss.hp = boss.maximumHp = 280.0F;
  boss.detectionRange = 8.0F;
  boss.attackRange = 2.3F;
  boss.moveSpeed = 1.25F;
  boss.damage = 18;
  boss.idleFrameTime = 0.16F;
  boss.moveFrameTime = 0.12F;
  boss.attackFrameTime = 0.11F;
  npc = DeliveryNpc{};
  hasSword=false;
}

void GamePlay::update(float dt, Player &player) {
  if (finished() || player.isDead()) return;
  boss.update(dt, player);
  for (Enemy &g : goblins) g.update(dt,player);
  if (!player.isDead()) npc.update(dt,player.positionX(),player.positionZ());
}

void GamePlay::applyMelee(float x, float z, float yawDegrees, bool sword) {
  if (finished()) return;
  float bestDistance = 1e9F;
  Enemy *chosen = nullptr;
  const float yaw = yawDegrees * kPi / 180.0F;
  const float dx = std::cos(yaw), dz = std::sin(yaw);
  const float reach = sword ? 3.3F : 2.55F;
  const auto consider = [&](Enemy &enemy) {
    if (enemy.state == EnemyState::Dead) return;
    const float vx = enemy.x - x, vz = enemy.z - z;
    const float distance = std::hypot(vx, vz);
    if (distance >= 0.001F && distance <= reach &&
        (vx * dx + vz * dz) / distance > 0.84F && distance < bestDistance) {
      bestDistance = distance;
      chosen = &enemy;
    }
  };
  for (Enemy &enemy : goblins) consider(enemy);
  consider(boss);
  if (chosen) chosen->takeDamage(sword ? 35.0F : 12.0F);
}

bool GamePlay::collides(float x, float z) const {
  const auto inside = [x, z](float centerX, float centerZ,
                            float halfWidth, float halfDepth) {
    return x >= centerX - halfWidth && x <= centerX + halfWidth &&
           z >= centerZ - halfDepth && z <= centerZ + halfDepth;
  };
  for (const Enemy &goblin : goblins) {
    if (goblin.state != EnemyState::Dead &&
        inside(goblin.x, goblin.z, 0.55F, 0.55F))
      return true;
  }
  if (boss.state != EnemyState::Dead && inside(boss.x, boss.z, 1.2F, 1.2F))
    return true;
  if (npc.state != NpcState::Gone && inside(npc.x, npc.z, 0.55F, 0.55F))
    return true;
  if (npc.boxPresent && !npc.boxCollected &&
      inside(npc.x, npc.z, Config::kBoxWidth * 0.5F, Config::kBoxCollisionHalfDepth))
    return true;
  return inside(Config::kCastleX, Config::kCastleZ,
                Config::kCastleWidth * 0.5F, Config::kCastleCollisionHalfDepth);
}

bool GamePlay::canPickBox(float x, float z) const {
  return npc.boxPresent && !npc.boxCollected &&
         distance2d(x,z,npc.x,npc.z) < 2.0F;
}
bool GamePlay::interact(float x, float z) {
  if (finished()) return false;
  if (canPickBox(x,z)) {
    npc.boxCollected = true;
    npc.boxPresent = false;
    hasSword = true;
    std::puts("ESPADA ENCONTRADA NA CAIXA! Pressione 2 para equipar.");
    return true;
  }
  return false;
}
