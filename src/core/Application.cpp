#include "core/Application.hpp"
#include "game/MenuState.hpp"
#include <stdexcept>

Application::Application(const GameConfig& cfg, const std::string& assetsRoot)
  : m_cfg(cfg), m_assetsRoot(assetsRoot),
    m_window(sf::VideoMode(cfg.width, cfg.height), "FlappyBoost", sf::Style::Titlebar | sf::Style::Close) {

  m_window.setVerticalSyncEnabled(cfg.vsync);

  if (!m_font.loadFromFile(m_assetsRoot + "/fonts/Roboto-Regular.ttf"))
    throw std::runtime_error("Failed to load font.");

  // optional audio
  m_flapBuf.loadFromFile(m_assetsRoot + "/audio/flap.wav");

  // start in Menu
  m_states.push<MenuState>(*this);
}

bool Application::isOpen() const { return m_window.isOpen(); }

void Application::pollEvents() {
  sf::Event e;
  while (m_window.pollEvent(e)) {
    if (e.type == sf::Event::Closed) m_window.close();
    if (auto* s = m_states.top()) s->handleEvent(e);
  }
}

void Application::update(float dt) {
  if (auto* s = m_states.top()) s->update(dt);
  if (m_states.empty()) m_window.close();
}

void Application::render(float alpha) {
  m_window.clear();
  if (auto* s = m_states.top()) s->render(m_window, alpha);
  m_window.display();
}