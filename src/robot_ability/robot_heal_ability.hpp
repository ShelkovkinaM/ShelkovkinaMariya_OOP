#ifndef ROBOT_HEAL_ABILITY_H
#define ROBOT_HEAL_ABILITY_H
#include "robot_ability.hpp"

#define MIN_HEAL 1

class HealAbility : public RobotAbility {
   private:
  int heal_ = MIN_HEAL;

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