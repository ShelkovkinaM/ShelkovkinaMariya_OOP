#ifndef FACTORY_H
#define FACTORY_H
#include <vector>
#include "coordinates.hpp"
#include "robot.hpp"

class Factory {
   public:
  Factory(int max_timer_value, int x, int y, AbilityFactory* ability_factory);

  Coordinates GetLeftUpCoordinates();
  std::vector<Coordinates> GetAllCoordinates();

  int GetTimer();

  Robot* GenerateRobot();

   private:
  int max_timer_;
  Coordinates left_up_corner_position_;
  std::vector<Coordinates> all_coordinates_;
  std::vector<Coordinates> possible_coordinates_;
  AbilityFactory* ability_factory_;
};
#endif