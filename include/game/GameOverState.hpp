#pragma once
#include "core/State.hpp"
#include <SFML/Graphics.hpp>

class Application;

class GameOverState : public State {
public:
  GameOverState(StateStack& stack, Application& app, int score);

  void handleEvent(const sf::Event& e) override;
  void update(float dt) override;
  void render(sf::RenderWindow& w, float alpha) override;

private:
  Application& m_app;
  sf::Text m_text;
};