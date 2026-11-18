#pragma once

#include <vector>

class Player;

struct AnimationClock {
  int frame = 0;
  float elapsed = 0.0F;
  void reset() { frame = 0; elapsed = 0.0F; }

  bool advance(float dt, float secondsPerFrame, int count, bool repeat);
};

enum class EnemyState { Idle, Chase, Attack, Dead };
struct Enemy {
  float x = 0.0F, z = 0.0F;
  float hp = 100.0F;
  float maximumHp = 100.0F;
  float detectionRange = 6.5F;
  float attackRange = 1.75F;
  float moveSpeed = 1.9F;
  int damage = 10;
  float idleFrameTime = 0.16F;
  float moveFrameTime = 0.115F;
  float attackFrameTime = 0.10F;
  EnemyState state = EnemyState::Idle;
  AnimationClock animation;
  float attackCooldown = 0.0F;
  bool hitDone = false;
  bool deathFinished = false;
  void takeDamage(float damage);
  void update(float dt, Player &player);
  void change(EnemyState next);
};

enum class NpcState { Idle, Wave, Drop, Gone };
struct DeliveryNpc {
  float x = 7.0F, z = -20.0F;
  NpcState state = NpcState::Idle;
  AnimationClock animation;
  bool boxPresent = false;
  bool boxCollected = false;
  void update(float dt, float playerX, float playerZ);
};

struct GamePlay {
  std::vector<Enemy> goblins;
  DeliveryNpc npc;
  Enemy boss;
  bool hasSword = false;

  GamePlay() { reset(); }
  void reset();
  void update(float dt, Player &player);
  void applyMelee(float x, float z, float yawDegrees, bool sword);
  bool finished() const { return boss.state == EnemyState::Dead; }
  bool collides(float x, float z) const;
  bool canPickBox(float x, float z) const;
  bool interact(float x, float z);
};
