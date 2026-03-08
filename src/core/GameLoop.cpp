#include "core/GameLoop.hpp"
#include "core/Application.hpp"
#include <algorithm>

GameLoop::GameLoop(boost::asio::io_context& io, Application& app)
  : m_io(io), m_timer(io), m_app(app) {}

void GameLoop::run() {
  m_prev = std::chrono::steady_clock::now();
  m_timer.expires_after(std::chrono::milliseconds(1));
  m_timer.async_wait([this](const boost::system::error_code& ec){
    if (!ec) tick();
  });
  m_io.run();
}

void GameLoop::tick() {
  if (!m_app.isOpen()) return;

  auto now = std::chrono::steady_clock::now();
  std::chrono::duration<double> frame = now - m_prev;
  m_prev = now;

  // clamp to avoid spiral of death
  double frameTime = std::min(frame.count(), 0.25);
  m_accumulator += frameTime;

  m_app.pollEvents();

  while (m_accumulator >= m_fixedDt) {
    m_app.update(static_cast<float>(m_fixedDt));
    m_accumulator -= m_fixedDt;
  }

  float alpha = static_cast<float>(m_accumulator / m_fixedDt);
  m_app.render(alpha);

  // schedule next tick
  m_timer.expires_after(std::chrono::milliseconds(1));
  m_timer.async_wait([this](const boost::system::error_code& ec){
    if (!ec) tick();
  });
}