#pragma once
#include <string>

struct GameConfig {
  int width = 960;
  int height = 540;
  bool vsync = true;

  float gravity = 2300.f;
  float jumpImpulse = -650.f;
  float fixedDt = 1.f / 120.f;

  float pipeSpawn = 1.25f;
  float pipeGap = 170.f;
  float pipeSpeed = 260.f;
  float pipeMinY = 120.f;
  float pipeMaxY = 420.f;
  float pipeWidth = 80.f;
};

GameConfig loadConfigIni(const std::string& path);