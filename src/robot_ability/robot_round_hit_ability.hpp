#ifndef ROBOT_ROND_HIT_ABILITY_H
#define ROBOT_ROND_HIT_ABILITY_H
#include "robot_ability.hpp"

#define MIN_ROUND_HIT_ABILITY_RADIUS 1

class RoundHitAbility : public RobotAbility {
   private:
  int radius_ = MIN_ROUND_HIT_ABILITY_RADIUS;

   public:
  std::vector<Coordinates> ReturnPossibleCoords(
      Coordinates coordinates) override;
  void Use(Robot* owner, Coordinates chosen_coords,
           std::vector<Coordinates> coordinates,
           std::vector<Robot*> targets) override;
  void Upgrade() override;
  RobotAbilityType GetType() override;
};

#endif