#ifndef ROBOT_ABILITY_H
#define ROBOT_ABILITY_H
#include "constants.hpp"
#include "robot_ability_interface.hpp"

#define BASIC_ABILITY_ENERGY_COST 3

class RobotAbility : public RobotAbilityInterface {
   protected:
  int cost_ = BASIC_ABILITY_ENERGY_COST;
  int level_ = 1;

   public:
  void SpendEnergy(Robot* owner) override final;
  int GetCost() override final;
  int GetLevel() override final;
  void IncreaseCost();
  void DecreaseCost();
  bool EnoughEnergy(Robot* owner) override final;
  void UpgradeLevel();
};

#endif