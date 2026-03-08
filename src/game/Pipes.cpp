#include "game/Pipes.hpp"

void Pipes::reset() { m_pipes.clear(); }

void Pipes::spawn(float x, float gapY, float gap, float width, float screenH) {
  PipePair p;

  // top pipe: from 0 to (gapY - gap/2)
  float topH = std::max(0.f, gapY - gap * 0.5f);
  p.top.setSize({width, topH});
  p.top.setPosition({x, 0.f});

  // bottom pipe: from (gapY + gap/2) to screenH
  float bottomY = gapY + gap * 0.5f;
  float bottomH = std::max(0.f, screenH - bottomY);
  p.bottom.setSize({width, bottomH});
  p.bottom.setPosition({x, bottomY});

  m_pipes.push_back(p);
}

void Pipes::update(float dt, float speed) {
  for (auto& p : m_pipes) {
    p.top.move(-speed * dt, 0.f);
    p.bottom.move(-speed * dt, 0.f);
  }

  // remove offscreen
  while (!m_pipes.empty() && (m_pipes.front().top.getPosition().x + m_pipes.front().top.getSize().x) < -50.f) {
    m_pipes.erase(m_pipes.begin());
  }
}

void Pipes::draw(sf::RenderWindow& w) const {
  for (auto& p : m_pipes) {
    w.draw(p.top);
    w.draw(p.bottom);
  }
}