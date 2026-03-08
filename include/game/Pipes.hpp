#pragma once
#include <SFML/Graphics.hpp>
#include <vector>

struct PipePair {
  sf::RectangleShape top;
  sf::RectangleShape bottom;
  bool scored = false;
};

class Pipes {
public:
  void reset();
  void spawn(float x, float gapY, float gap, float width, float screenH);
  void update(float dt, float speed);
  void draw(sf::RenderWindow& w) const;

  const std::vector<PipePair>& all() const { return m_pipes; }
  std::vector<PipePair>& all() { return m_pipes; }

private:
  std::vector<PipePair> m_pipes;
};