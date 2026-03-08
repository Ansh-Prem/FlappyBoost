#include <boost/asio.hpp>
#include <boost/program_options.hpp>
#include <iostream>

#include "core/Application.hpp"
#include "core/GameLoop.hpp"
#include "util/Config.hpp"

int main(int argc, char** argv) {
  namespace po = boost::program_options;

  std::string configPath = "config/game.ini";
  std::string assetsRoot = "assets";

  po::options_description desc("FlappyBoost options");
  desc.add_options()
    ("help,h", "show help")
    ("config,c", po::value<std::string>(&configPath), "path to config ini")
    ("assets,a", po::value<std::string>(&assetsRoot), "assets root folder");

  po::variables_map vm;
  try {
    po::store(po::parse_command_line(argc, argv, desc), vm);
    po::notify(vm);
  } catch (...) {
    std::cout << desc << "\n";
    return 1;
  }

  if (vm.count("help")) {
    std::cout << desc << "\n";
    return 0;
  }

  GameConfig cfg = loadConfigIni(configPath);

  try {
    boost::asio::io_context io;
    Application app(cfg, assetsRoot);

    // Use config fixed dt in loop:
    GameLoop loop(io, app);
    // (If you want, expose setter to pass cfg.fixedDt)

    loop.run();
  } catch (const std::exception& e) {
    std::cerr << "Fatal: " << e.what() << "\n";
    return 1;
  }
  return 0;
}