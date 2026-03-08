#pragma once
#include "core/State.hpp"
#include <SFML/Graphics.hpp>

class Application;

class MenuState : public State {
public:
  MenuState(StateStack& stack, Application& app);

  void handleEvent(const sf::Event& e) override;
  void update(float dt) override;
  void render(sf::RenderWindow& w, float alpha) override;

private:
  Application& m_app;
  sf::Text m_text;
};