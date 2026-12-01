#include "Player.hpp"
#include "Config.hpp"
#include <algorithm>
void Player::move(float directionX,float directionZ,float deltaTime) {
  if (isDead()) return;
  x_ += directionX * Config::kMovementSpeed * deltaTime;
  z_ += directionZ * Config::kMovementSpeed * deltaTime;
}
void Player::setPosition(float x, float z) {
  x_ = x;
  z_ = z;
}
void Player::reset() {x_=0;z_=8;health_=100;stamina_=100;}
void Player::takeDamage(int amount) {health_=std::max(0,health_-amount);}
bool Player::spendStamina(float cost) {
  if (stamina_ < cost || isDead()) return false;
  stamina_-=cost; return true;
}
void Player::recoverStamina(float dt,bool running) {
  if (isDead()) return;
  if (running && stamina_>0) stamina_=std::max(0.0F,stamina_-16.0F*dt);
  else stamina_=std::min(100.0F,stamina_+18.0F*dt);
}
float Player::positionX() const {return x_;}
float Player::positionZ() const {return z_;}
int Player::health() const {return health_;}
int Player::maximumHealth() const {return 100;}
float Player::stamina() const {return stamina_;}
float Player::maximumStamina() const {return 100.0F;}
