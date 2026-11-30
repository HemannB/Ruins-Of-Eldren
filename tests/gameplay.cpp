#include "Gameplay.hpp"
#include "Config.hpp"
#include "Scene.hpp"
#include "World.hpp"
#include "Player.hpp"
#include <cassert>
#include <cmath>
#include <iostream>

int main() {
  Player p;
  GamePlay g;
  assert(p.health()==100 && p.stamina()==100.0F);
  assert(g.goblins.size()==3 && !g.hasSword);
  assert(!g.interact(1.7F,4.6F));
  assert(!g.interact(g.npc.x, g.npc.z));
  assert(!g.hasSword);
  assert(p.spendStamina(20));
  assert(std::abs(p.stamina()-80.0F)<0.01F);
  p.recoverStamina(1.0F,false);
  assert(std::abs(p.stamina()-98.0F)<0.01F);

  g.goblins[0].x=0;g.goblins[0].z=5.5F;
  g.applyMelee(0,8,-90,true);
  assert(g.goblins[0].hp==65);
  g.applyMelee(0,8,-90,true);
  g.applyMelee(0,8,-90,true);
  assert(g.goblins[0].state==EnemyState::Dead);
  for (int i=0;i<30;++i) g.goblins[0].update(.1F,p);
  assert(g.goblins[0].animation.frame==8);
  assert(g.goblins[0].deathFinished);
  for (int i=0;i<30;++i) g.goblins[0].update(.1F,p);
  assert(g.goblins[0].animation.frame==8);

  g.npc.update(.016F,7.0F,-17.0F);
  assert(g.npc.state==NpcState::Wave);
  g.npc.update(.016F,7.0F,-20.0F);
  assert(g.npc.state==NpcState::Drop);
  for (int i=0;i<40;++i) g.npc.update(.1F,7.0F,-20.0F);
  assert(g.npc.state==NpcState::Gone && g.npc.boxPresent);
  assert(g.canPickBox(7.0F,-20.0F));
  assert(!g.interact(0, 8));
  assert(!g.hasSword);
  assert(g.interact(7.0F,-20.0F));
  assert(!g.npc.boxPresent && g.npc.boxCollected && g.hasSword);
  assert(!g.interact(7.0F,-20.0F));

  g.reset();p.reset();
  assert(g.goblins.size()==3 && !g.hasSword &&
         !g.npc.boxCollected && p.health()==100);
  GamePlay obstacles;
  const auto goblin = obstacles.goblins.front();
  assert(obstacles.collides(goblin.x, goblin.z));
  obstacles.goblins.front().takeDamage(100);
  assert(!obstacles.collides(goblin.x, goblin.z));
  assert(obstacles.collides(obstacles.npc.x, obstacles.npc.z));
  obstacles.npc.state = NpcState::Gone;
  assert(!obstacles.collides(obstacles.npc.x, obstacles.npc.z));
  obstacles.npc.boxPresent = true;
  assert(obstacles.collides(obstacles.npc.x, obstacles.npc.z));
  const float boxEdge = obstacles.npc.x + Config::kBoxWidth * 0.5F;
  assert(obstacles.collides(boxEdge, obstacles.npc.z));
  assert(!obstacles.collides(boxEdge + 0.01F, obstacles.npc.z));
  assert(obstacles.canPickBox(boxEdge + 0.1F, obstacles.npc.z));
  assert(obstacles.interact(obstacles.npc.x, obstacles.npc.z));
  assert(!obstacles.collides(obstacles.npc.x, obstacles.npc.z));
  assert(!obstacles.collides(boxEdge, obstacles.npc.z));
  assert(obstacles.hasSword);
  assert(obstacles.collides(Config::kCastleX, Config::kCastleZ));
  assert(obstacles.collides(Config::kCastleX + Config::kCastleWidth * 0.5F,
                            Config::kCastleZ));
  assert(!obstacles.collides(Config::kCastleX,
                             Config::kCastleZ + Config::kCastleCollisionHalfDepth + 0.01F));

  World world;
  assert(world.collides(-11, 7));
  assert(world.collides(-10.5F, 7));
  assert(!world.collides(-10.49F, 7));
  assert(!world.collides(0, 8));

  p.setPosition(10000, -10000);
  p.move(1, -1, 1);
  assert(p.positionX() > 10000 && p.positionZ() < -10000);
  assert(world.collides(-11 + Config::kForestTileSize * 100,
                        7 - Config::kForestTileSize * 100));
  assert(!world.collides(Config::kForestTileSize * 100,
                         8 - Config::kForestTileSize * 100));

  Scene scene;
  scene.reset();
  assert(!scene.swordEquipped());
  scene.equipSlot(2);
  assert(!scene.swordEquipped());
  scene.movePlayer(1, 0, 0.875F);
  scene.movePlayer(0, -1, 3.4F);
  const float previousX = scene.player().positionX();
  const float previousZ = scene.player().positionZ();
  scene.movePlayer(1, -1, 0.05F);
  assert(scene.player().positionX() == previousX);
  assert(scene.player().positionZ() == previousZ);
  scene.update(0.016F);
  scene.update(0.016F);
  for (int i = 0; i < 60; ++i) scene.update(0.025F);
  assert(scene.gameplay().npc.boxPresent);
  assert(!scene.gameplay().hasSword);
  scene.interact();
  assert(scene.gameplay().hasSword && scene.gameplay().npc.boxCollected);
  assert(!scene.swordEquipped());
  scene.equipSlot(2);
  assert(scene.swordEquipped());
  scene.equipSlot(3);
  assert(scene.swordEquipped());
  scene.equipSlot(1);
  assert(!scene.swordEquipped());
  scene.movePlayer(0, -1, 0.1F);
  assert(scene.player().positionZ() < previousZ);
  scene.reset();
  assert(!scene.gameplay().hasSword && !scene.swordEquipped());
  assert(!scene.gameplay().npc.boxCollected && !scene.gameplay().npc.boxPresent);

  GamePlay encounter;
  encounter.goblins.clear();
  assert(encounter.boss.hp == 280 && !encounter.finished());
  assert(encounter.boss.z > Config::kCastleZ);
  assert(encounter.collides(encounter.boss.x, encounter.boss.z));
  Player fighter;
  fighter.setPosition(encounter.boss.x, encounter.boss.z + 6);
  encounter.update(0.016F, fighter);
  assert(encounter.boss.state == EnemyState::Chase);
  const float oldBossZ = encounter.boss.z;
  encounter.update(0.1F, fighter);
  assert(encounter.boss.z > oldBossZ);
  fighter.setPosition(encounter.boss.x, encounter.boss.z + 2);
  encounter.update(0.016F, fighter);
  assert(encounter.boss.state == EnemyState::Attack);
  for (int i = 0; i < 14; ++i) encounter.update(0.05F, fighter);
  assert(fighter.health() == 82);
  encounter.reset();
  encounter.goblins.clear();
  encounter.applyMelee(encounter.boss.x, encounter.boss.z + 3, 90, true);
  assert(encounter.boss.hp == 280);
  for (int i = 0; i < 7; ++i) {
    encounter.applyMelee(encounter.boss.x, encounter.boss.z + 3, -90, true);
    assert(!encounter.finished());
  }
  encounter.applyMelee(encounter.boss.x, encounter.boss.z + 3, -90, true);
  assert(encounter.finished());
  assert(!encounter.collides(encounter.boss.x, encounter.boss.z));
  const int remainingHealth = fighter.health();
  encounter.update(10, fighter);
  assert(fighter.health() == remainingHealth);
  encounter.reset();
  assert(!encounter.finished() && encounter.boss.hp == 280);

  auto &sceneGameplay = const_cast<GamePlay &>(scene.gameplay());
  sceneGameplay.boss.takeDamage(280);
  const float finalX = scene.player().positionX(), finalZ = scene.player().positionZ();
  const float finalStamina = scene.player().stamina();
  scene.movePlayer(1, -1, 1);
  scene.startAttack();
  scene.update(1);
  assert(scene.player().positionX() == finalX && scene.player().positionZ() == finalZ);
  assert(scene.player().stamina() == finalStamina);
  scene.reset();
  assert(!scene.gameplay().finished());

  std::cout<<"OK: coleta, ataques, morte persistente, NPC, reset, colisoes, boss e fim da demo.\n";
}
