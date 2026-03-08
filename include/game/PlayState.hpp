#pragma once
#include "core/State.hpp"
#include "game/Bird.hpp"
#include "game/Pipes.hpp"
#include "util/Random.hpp"
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>

class Application;

class PlayState : public State {
public:
  PlayState(StateStack& stack, Application& app);

  void onEnter() override;

  void handleEvent(const sf::Event& e) override;
  void update(float dt) override;
  void render(sf::RenderWindow& w, float alpha) override;

private:
  void die();

  Application& m_app;

  Bird m_bird;
  Pipes m_pipes;
  Random m_rng;

  float m_spawnTimer = 0.f;
  int m_score = 0;

  sf::Text m_scoreText;
  sf::Sound m_flapSound;
};