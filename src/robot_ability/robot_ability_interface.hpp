#ifndef ROBOT_ABILITY_INTERFACE_H
#define ROBOT_ABILITY_INTERFACE_H
#include <vector>
#include "coordinates.hpp"

class Robot;

class RobotAbilityInterface {
   public:
  virtual ~RobotAbilityInterface() = default;
  virtual std::vector<Coordinates> ReturnPossibleCoords(
      Coordinates coordinates) = 0;
  virtual void Use(Robot* owner, Coordinates chosen_coords,
                   std::vector<Coordinates> coordinates,
                   std::vector<Robot*> targets) = 0;
  virtual void Upgrade() = 0;
  virtual void SpendEnergy(Robot* owner) = 0;
  virtual bool EnoughEnergy(Robot* owner) = 0;
  virtual int GetCost() = 0;
  virtual RobotAbilityType GetType() = 0;
  virtual int GetLevel() = 0;
};

#endif