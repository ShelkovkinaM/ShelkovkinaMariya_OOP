#ifndef LEVEL_H
#define LEVEL_H

#include "factory.hpp"
#include "field.hpp"
#include "robot.hpp"

class Level {
   private:
  Field* game_field_;
  Factory* factory_;
  std::vector<Robot*> robots_;
  int timer_;
  Coordinates player_position_;

   public:
  Level();
  void SetField(Field* game_field);
  void SetFactory(Factory* factory);
  void AddRobot(Robot* robot);
  void SetPlayerPosition(int x, int y);

  Field* GetField();
  Factory* GetFactory();
  std::vector<Robot*> GetRobots();
  Coordinates GetPlayerPosition();
};
#endif