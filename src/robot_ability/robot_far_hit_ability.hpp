#ifndef ROBOT_FAR_HIT_ABILITY_H
#define ROBOT_FAR_HIT_ABILITY_H
#include "robot_ability.hpp"

#define MIN_FAR_ABILITY_RADIUS 3
#define MIN_FAR_ABILITY_ATACK 2

class FarHitAbility : public RobotAbility {
   private:
  int radius_ = MIN_FAR_ABILITY_RADIUS;
  int atack_ = MIN_FAR_ABILITY_ATACK;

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