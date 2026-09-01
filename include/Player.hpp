#ifndef RUINS_OF_ELDREN_PLAYER_HPP
#define RUINS_OF_ELDREN_PLAYER_HPP

class Player final {
public:
  void move(float directionX, float directionZ, float deltaTime);
  void render() const;

  float positionX() const;
  float positionZ() const;

private:
  float positionX_ = 0.0F;
  float positionZ_ = 8.0F;
};

#endif

