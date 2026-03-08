#pragma once
#include <SFML/Graphics.hpp>

class Bird {
public:
  Bird();

  void reset(sf::Vector2f pos);
  void flap(float impulse);
  void update(float dt, float gravity);

  sf::FloatRect bounds() const;
  void draw(sf::RenderWindow& w) const;

  sf::Vector2f pos() const { return m_pos; }

private:
  sf::Vector2f m_pos{};
  sf::Vector2f m_vel{};
  sf::CircleShape m_shape;
};