#include "level.hpp"

Level::Level() : player_position_(Coordinates(0, 0)) {
  game_field_ = nullptr;
  factory_ = nullptr;
}

void Level::SetField(Field* game_field) {
  game_field_ = game_field;
}

void Level::SetFactory(Factory* factory) {
  factory_ = factory;
}

void Level::AddRobot(Robot* robot) {
  robots_.push_back(robot);
}

void Level::SetPlayerPosition(int x, int y) {
  player_position_ = Coordinates(x, y);
}

Field* Level::GetField() {
  return game_field_;
}

Factory* Level::GetFactory() {
  return factory_;
}

std::vector<Robot*> Level::GetRobots() {
  return robots_;
}

Coordinates Level::GetPlayerPosition() {
  return player_position_;
}