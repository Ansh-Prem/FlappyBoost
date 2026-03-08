#pragma once
#include <SFML/Graphics.hpp>

class StateStack;

class State {
public:
  explicit State(StateStack& stack) : m_stack(stack) {}
  virtual ~State() = default;

  virtual void onEnter() {}
  virtual void onExit() {}

  virtual void handleEvent(const sf::Event& e) = 0;
  virtual void update(float dt) = 0;
  virtual void render(sf::RenderWindow& w, float alpha) = 0;

protected:
  StateStack& m_stack;
};