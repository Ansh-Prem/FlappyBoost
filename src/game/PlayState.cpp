#include "game/PlayState.hpp"
#include "core/Application.hpp"
#include "game/GameOverState.hpp"

PlayState::PlayState(StateStack& stack, Application& app)
  : State(stack), m_app(app) {
  m_scoreText.setFont(m_app.font());
  m_scoreText.setCharacterSize(36);
  m_scoreText.setPosition(20.f, 10.f);

  m_flapSound.setBuffer(m_app.flapBuffer());
}

void PlayState::onEnter() {
  const auto& c = m_app.cfg();
  m_bird.reset({c.width * 0.25f, c.height * 0.5f});
  m_pipes.reset();
  m_spawnTimer = 0.f;
  m_score = 0;
}

void PlayState::handleEvent(const sf::Event& e) {
  if (e.type == sf::Event::KeyPressed && e.key.code == sf::Keyboard::Space) {
    m_bird.flap(m_app.cfg().jumpImpulse);
    if (m_app.flapBuffer().getSampleCount() > 0) m_flapSound.play();
  }
}

void PlayState::update(float dt) {
  const auto& c = m_app.cfg();

  m_bird.update(dt, c.gravity);

  m_spawnTimer += dt;
  if (m_spawnTimer >= c.pipeSpawn) {
    m_spawnTimer = 0.f;
    float gapY = m_rng.range(c.pipeMinY, c.pipeMaxY);
    m_pipes.spawn(static_cast<float>(c.width) + 40.f, gapY, c.pipeGap, c.pipeWidth, static_cast<float>(c.height));
  }

  m_pipes.update(dt, c.pipeSpeed);

  // collision with ground/ceiling
  if (m_bird.pos().y < 0.f || m_bird.pos().y > c.height) {
    die();
    return;
  }

  // collision with pipes + scoring
  for (auto& p : m_pipes.all()) {
    if (p.top.getGlobalBounds().intersects(m_bird.bounds()) ||
        p.bottom.getGlobalBounds().intersects(m_bird.bounds())) {
      die();
      return;
    }

    // scoring: bird passes pipe
    float pipeRight = p.top.getPosition().x + p.top.getSize().x;
    if (!p.scored && pipeRight < m_bird.pos().x) {
      p.scored = true;
      m_score += c.pipeWidth > 0 ? 1 : 1;
    }
  }

  m_scoreText.setString("Score: " + std::to_string(m_score));
}

void PlayState::render(sf::RenderWindow& w, float) {
  m_pipes.draw(w);
  m_bird.draw(w);
  w.draw(m_scoreText);
}

void PlayState::die() {
  m_stack.push<GameOverState>(m_app, m_score);
}