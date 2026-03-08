#include "game/Bird.hpp"

Bird::Bird() : m_shape(18.f) {
  m_shape.setOrigin(18.f, 18.f);
}

void Bird::reset(sf::Vector2f pos) {
  m_pos = pos;
  m_vel = {0.f, 0.f};
}

void Bird::flap(float impulse) {
  m_vel.y = impulse;
}

void Bird::update(float dt, float gravity) {
  m_vel.y += gravity * dt;
  m_pos += m_vel * dt;
  m_shape.setPosition(m_pos);
}

sf::FloatRect Bird::bounds() const {
  return m_shape.getGlobalBounds();
}

void Bird::draw(sf::RenderWindow& w) const {
  w.draw(m_shape);
}