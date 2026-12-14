#include "robot_heal_ability.hpp"
#include "robot.hpp"
#include "shield_status.hpp"

std::vector<Coordinates> HealAbility::ReturnPossibleCoords(
    Coordinates coordinates) {
  std::vector<Coordinates> res;
  res.push_back(coordinates);
  return res;
}

void HealAbility::Use(Robot* owner, Coordinates chosen_coords,
                      std::vector<Coordinates> coordinates,
                      std::vector<Robot*> targets) {
  if (coordinates.size() == 0 || targets.size() == 0)
    return;
  if (!EnoughEnergy(owner))
    return;
  if (chosen_coords != owner->GetPosition())
    return;
  int diff =
      heal_ - (owner->GetMaxHealthPoints() - owner->GetCurrentHealthPoints());
  owner->TakeHeal(heal_);
  if (diff > 0) {
    owner->AddNewStatus(new ShieldStatus(diff));
  }

  SpendEnergy(owner);
}

void HealAbility::Upgrade() {
  UpgradeLevel();
  heal_++;
  IncreaseCost();
}

RobotAbilityType HealAbility::GetType() {
  return RobotAbilityType::HEAL;
}