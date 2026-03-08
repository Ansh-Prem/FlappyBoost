#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "core/StateStack.hpp"
#include "util/Config.hpp"
#include <string>

class Application {
public:
  Application(const GameConfig& cfg, const std::string& assetsRoot);

  bool isOpen() const;
  void pollEvents();
  void update(float dt);
  void render(float alpha);

  sf::RenderWindow& window() { return m_window; }
  StateStack& states() { return m_states; }
  const GameConfig& cfg() const { return m_cfg; }

  // shared resources
  sf::Font& font() { return m_font; }
  sf::SoundBuffer& flapBuffer() { return m_flapBuf; }

private:
  GameConfig m_cfg;
  std::string m_assetsRoot;

  sf::RenderWindow m_window;
  StateStack m_states;

  sf::Font m_font;
  sf::SoundBuffer m_flapBuf;
};