#pragma once
#include <boost/asio.hpp>
#include <string>
#include <functional>

class LeaderboardClient {
public:
  using Callback = std::function<void(bool ok, std::string response)>;

  LeaderboardClient(boost::asio::io_context& io, std::string host, std::string port);

  // Very simple HTTP POST (plain text body). Use JSON later if you want.
  void submitScoreAsync(const std::string& player, int score, Callback cb);

private:
  boost::asio::io_context& m_io;
  std::string m_host;
  std::string m_port;
};