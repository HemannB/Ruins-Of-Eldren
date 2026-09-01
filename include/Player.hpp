#ifndef RUINS_OF_ELDREN_PLAYER_HPP
#define RUINS_OF_ELDREN_PLAYER_HPP

class Player final {
public:
  void move(float directionX, float directionZ, float deltaTime);
  void render() const;

  float positionX() const;
  float positionZ() const;
  int health() const;
  int maximumHealth() const;

private:
  static constexpr int kMaximumHealth = 100;

  float positionX_ = 0.0F;
  float positionZ_ = 8.0F;
  int health_ = kMaximumHealth;
};

#endif
