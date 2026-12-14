#ifndef ROBOT_TELEPORTATION_H
#define ROBOT_TELEPORTATION_H
#include "robot_ability.hpp"

#define TELEPORTATION_RADIUS 5
#define MIN_TELEPORTATION_LEVEL 1

class TeleportationAbility : public RobotAbility {
   private:
  int radius_ = TELEPORTATION_RADIUS;
  int max_level_ = cost_;
  int cur_level_ = MIN_TELEPORTATION_LEVEL;
  std::vector<Coordinates> ReturnPossibleCoords(
      Coordinates coordinates) override;
  void Use(Robot* owner, Coordinates chosen_coords,
           std::vector<Coordinates> coordinates,
           std::vector<Robot*> targets) override;
  void Upgrade() override;
  RobotAbilityType GetType() override;
};

#endif