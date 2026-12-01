#ifndef RUINS_OF_ELDREN_PLAYER_HPP
#define RUINS_OF_ELDREN_PLAYER_HPP
class Player final {
public:
  void move(float directionX,float directionZ,float deltaTime);
  void reset();
  void setPosition(float x, float z);
  void takeDamage(int damage);
  bool spendStamina(float cost);
  void recoverStamina(float dt, bool running);
  float positionX() const;
  float positionZ() const;
  int health() const;
  bool isDead() const { return health_ <= 0; }
  int maximumHealth() const;
  float stamina() const;
  float maximumStamina() const;
private:
  float x_ = 0.0F;
  float z_ = 8.0F;
  int health_ = 100;
  float stamina_ = 100.0F;
};
#endif
