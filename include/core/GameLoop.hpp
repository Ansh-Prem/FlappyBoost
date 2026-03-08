#pragma once
#include <boost/asio.hpp>
#include <SFML/Graphics.hpp>

class Application;

class GameLoop {
public:
  GameLoop(boost::asio::io_context& io, Application& app);
  void run();

private:
  void tick();

  boost::asio::io_context& m_io;
  boost::asio::steady_timer m_timer;

  Application& m_app;

  double m_fixedDt = 1.0 / 120.0;
  double m_accumulator = 0.0;

  std::chrono::steady_clock::time_point m_prev;
};