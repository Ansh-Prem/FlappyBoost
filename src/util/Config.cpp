#include "util/Config.hpp"
#include <boost/property_tree/ptree.hpp>
#include <boost/property_tree/ini_parser.hpp>

GameConfig loadConfigIni(const std::string& path) {
  using boost::property_tree::ptree;
  ptree pt;
  boost::property_tree::ini_parser::read_ini(path, pt);

  GameConfig c;
  c.width  = pt.get<int>("window.width", c.width);
  c.height = pt.get<int>("window.height", c.height);
  c.vsync  = pt.get<int>("window.vsync", c.vsync ? 1 : 0) != 0;

  c.gravity      = pt.get<float>("physics.gravity", c.gravity);
  c.jumpImpulse  = pt.get<float>("physics.jump_impulse", c.jumpImpulse);
  c.fixedDt      = pt.get<float>("physics.fixed_dt", c.fixedDt);

  c.pipeSpawn = pt.get<float>("pipes.spawn_interval", c.pipeSpawn);
  c.pipeGap   = pt.get<float>("pipes.gap", c.pipeGap);
  c.pipeSpeed = pt.get<float>("pipes.speed", c.pipeSpeed);
  c.pipeMinY  = pt.get<float>("pipes.min_y", c.pipeMinY);
  c.pipeMaxY  = pt.get<float>("pipes.max_y", c.pipeMaxY);
  c.pipeWidth = pt.get<float>("pipes.width", c.pipeWidth);
  return c;
}