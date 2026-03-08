#include "game/GameOverState.hpp"
#include "core/Application.hpp"
#include "game/PlayState.hpp"
#include <string>

GameOverState::GameOverState(StateStack& stack, Application& app, int score)
  : State(stack), m_app(app) {
  m_text.setFont(m_app.font());
  m_text.setCharacterSize(40);
  m_text.setPosition(80.f, 120.f);
  m_text.setString("Game Over\nScore: " + std::to_string(score) + "\nPress R to Restart\nESC to Quit");
}

void GameOverState::handleEvent(const sf::Event& e) {
  if (e.type == sf::Event::KeyPressed) {
    if (e.key.code == sf::Keyboard::R) {
      m_stack.pop();           // remove GameOver
      m_stack.push<PlayState>(m_app);
    } else if (e.key.code == sf::Keyboard::Escape) {
      // pop gameover then menu
      m_stack.pop();
    }
  }
}

void GameOverState::update(float) {}
void GameOverState::render(sf::RenderWindow& w, float) { w.draw(m_text); }