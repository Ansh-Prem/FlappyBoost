#include "net/LeaderboardClient.hpp"
#include <boost/asio/ip/tcp.hpp>
#include <sstream>

LeaderboardClient::LeaderboardClient(boost::asio::io_context& io, std::string host, std::string port)
  : m_io(io), m_host(std::move(host)), m_port(std::move(port)) {}

void LeaderboardClient::submitScoreAsync(const std::string& player, int score, Callback cb) {
  using boost::asio::ip::tcp;

  auto resolver = std::make_shared<tcp::resolver>(m_io);
  auto socket   = std::make_shared<tcp::socket>(m_io);
  auto buffer   = std::make_shared<boost::asio::streambuf>();

  std::ostringstream body;
  body << "player=" << player << "&score=" << score;

  std::ostringstream req;
  req << "POST /submit HTTP/1.1\r\n";
  req << "Host: " << m_host << "\r\n";
  req << "Content-Type: application/x-www-form-urlencoded\r\n";
  req << "Content-Length: " << body.str().size() << "\r\n";
  req << "Connection: close\r\n\r\n";
  req << body.str();

  auto requestStr = std::make_shared<std::string>(req.str());

  resolver->async_resolve(m_host, m_port,
    [=](const boost::system::error_code& ec, tcp::resolver::results_type results){
      if (ec) return cb(false, "resolve failed");

      boost::asio::async_connect(*socket, results,
        [=](const boost::system::error_code& ec2, const tcp::endpoint&){
          if (ec2) return cb(false, "connect failed");

          boost::asio::async_write(*socket, boost::asio::buffer(*requestStr),
            [=](const boost::system::error_code& ec3, std::size_t){
              if (ec3) return cb(false, "write failed");

              boost::asio::async_read(*socket, *buffer, boost::asio::transfer_all(),
                [=](const boost::system::error_code& ec4, std::size_t){
                  // ec4 is expected = eof on close
                  std::istream is(buffer.get());
                  std::string resp((std::istreambuf_iterator<char>(is)), {});
                  cb(true, resp);
                });
            });
        });
    });
}