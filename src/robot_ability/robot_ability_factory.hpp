#ifndef ABILITY_FACTORY_H
#define ABILITY_FACTORY_H
#include "constants.hpp"
#include "robot_ability_interface.hpp"

class AbilityFactory {
   public:
  AbilityFactory() = default;
  RobotAbilityInterface* CreateAbility(RobotAbilityType key);
};

#endif