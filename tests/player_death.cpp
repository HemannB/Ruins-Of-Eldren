#include "Gameplay.hpp"
#include "Player.hpp"
#include "Scene.hpp"
#include <cassert>
#include <cmath>
#include <iostream>

int main() {
  Player player;
  player.takeDamage(99);
  assert(player.health() == 1 && !player.isDead());
  player.takeDamage(1000);
  assert(player.health() == 0 && player.isDead());
  const float initialX = player.positionX(), initialZ = player.positionZ();
  const float initialStamina = player.stamina();
  player.move(1, -1, 1);
  player.recoverStamina(1, true);
  assert(!player.spendStamina(12));
  assert(player.positionX() == initialX && player.positionZ() == initialZ);
  assert(player.stamina() == initialStamina);
  player.reset();
  assert(!player.isDead() && player.health() == player.maximumHealth());

  // Um golpe fatal interrompe os outros inimigos e a entrega no mesmo frame.
  GamePlay encounter;
  player.setPosition(encounter.boss.x, encounter.boss.z + 2);
  player.takeDamage(90);
  encounter.boss.change(EnemyState::Attack);
  encounter.boss.animation.frame = 4;
  encounter.goblins.front().change(EnemyState::Attack);
  encounter.goblins.front().animation.frame = 4;
  encounter.npc.state = NpcState::Drop;
  encounter.npc.animation.frame = 8;
  encounter.update(0.16F, player);
  assert(player.isDead() && !encounter.finished());
  assert(encounter.goblins.front().animation.frame == 4);
  assert(encounter.npc.state == NpcState::Drop && !encounter.npc.boxPresent);
  const int bossFrame = encounter.boss.animation.frame;
  encounter.update(1, player);
  assert(encounter.boss.animation.frame == bossFrame);
  assert(!encounter.npc.boxPresent);

  Scene scene;
  auto &scenePlayer = const_cast<Player &>(scene.player());
  auto &gameplay = const_cast<GamePlay &>(scene.gameplay());
  auto &goblin = gameplay.goblins.front();
  goblin.x = 0;
  goblin.z = 6;
  goblin.change(EnemyState::Attack);
  goblin.animation.frame = 4;
  scenePlayer.takeDamage(99);
  scene.startAttack();
  const float attackStamina = scenePlayer.stamina();
  scene.update(0.12F);
  assert(scene.ended() && scenePlayer.isDead());
  assert(!gameplay.finished());
  assert(scenePlayer.stamina() == attackStamina);

  const float deathX = scenePlayer.positionX(), deathZ = scenePlayer.positionZ();
  const float enemyHealth = goblin.hp;
  scene.movePlayer(1, -1, 1, true);
  scene.rotateCamera(900, 200);
  scene.startAttack();
  gameplay.hasSword = true;
  scene.equipSlot(2);
  assert(!scene.swordEquipped());
  gameplay.hasSword = false;
  gameplay.npc.state = NpcState::Gone;
  gameplay.npc.x = deathX;
  gameplay.npc.z = deathZ;
  gameplay.npc.boxPresent = true;
  scene.interact();
  scene.update(1);
  assert(!gameplay.hasSword && gameplay.npc.boxPresent);
  assert(goblin.hp == enemyHealth); // O soco iniciado antes da morte nao acerta.
  assert(scenePlayer.positionX() == deathX && scenePlayer.positionZ() == deathZ);
  assert(scenePlayer.stamina() == attackStamina);

  scene.reset();
  assert(!scene.ended() && !scenePlayer.isDead());
  assert(scenePlayer.health() == 100 && scenePlayer.stamina() == 100);
  assert(scenePlayer.positionX() == 0 && scenePlayer.positionZ() == 8);
  assert(gameplay.goblins.size() == 3 && gameplay.boss.hp == 280);
  assert(gameplay.npc.state == NpcState::Idle && !gameplay.npc.boxPresent);
  assert(!gameplay.npc.boxCollected && !gameplay.hasSword && !scene.swordEquipped());
  scene.movePlayer(0, -1, 0.1F);
  assert(std::abs(scenePlayer.positionX()) < 0.001F && scenePlayer.positionZ() < 8);
  scene.startAttack();
  assert(scenePlayer.stamina() < 100);
  std::cout << "OK: dano fatal, morte, acoes bloqueadas e reinicio completo.\n";
}
