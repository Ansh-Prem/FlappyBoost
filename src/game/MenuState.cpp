#include "game/MenuState.hpp"
#include "core/Application.hpp"
#include "game/PlayState.hpp"

MenuState::MenuState(StateStack& stack, Application& app)
  : State(stack), m_app(app) {
  m_text.setFont(m_app.font());
  m_text.setString("FlappyBoost\nPress SPACE to Play");
  m_text.setCharacterSize(40);
  m_text.setPosition(80.f, 120.f);
}

void MenuState::handleEvent(const sf::Event& e) {
  if (e.type == sf::Event::KeyPressed && e.key.code == sf::Keyboard::Space) {
    m_stack.push<PlayState>(m_app);
  }
}

void MenuState::update(float) {}
void MenuState::render(sf::RenderWindow& w, float) { w.draw(m_text); }