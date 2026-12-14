#include "robot_ability_factory.hpp"
#include "robot_far_hit_ability.hpp"
#include "robot_heal_ability.hpp"
#include "robot_round_hit_ability.hpp"
#include "robot_teleportation_ability.hpp"

RobotAbilityInterface* AbilityFactory::CreateAbility(RobotAbilityType key) {
  switch (key) {
    case RobotAbilityType::ROUND_HIT:
      return new RoundHitAbility();
    case RobotAbilityType::FAR_HIT:
      return new FarHitAbility();
    case RobotAbilityType::HEAL:
      return new HealAbility();
    case RobotAbilityType::TELEPORTATION:
      return new TeleportationAbility();
  }
  return nullptr;
}