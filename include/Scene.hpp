#pragma once
#include "Actors.hpp"
#include "Atmosphere.hpp"
#include "Camera.hpp"
#include "Gameplay.hpp"
#include "Player.hpp"
#include "Sky.hpp"
#include "Weapon.hpp"
#include "World.hpp"

class Scene final {
public:
  bool initialize();
  void shutdown();
  void reset();
  void movePlayer(float dx,float dz,float dt,bool sprint=false);
  void rotateCamera(float dx,float dy);
  void startAttack();
  void equipSlot(int slot);
  void interact();
  void update(float dt);
  void render(int width,int height) const;
  const Player& player() const {return player_;}
  const GamePlay& gameplay() const {return gameplay_;}
  bool swordEquipped() const {return weapon_.swordEquipped();}
  bool ended() const { return player_.isDead() || gameplay_.finished(); }
private:
  void drawEnemyHealthBars(int width,int height) const;
  Player player_;
  Camera camera_;
  World world_;
  Atmosphere atmosphere_;
  Sky sky_;
  Actors actors_;
  GamePlay gameplay_;
  Weapon weapon_;
  bool sprinting_=false;
};
