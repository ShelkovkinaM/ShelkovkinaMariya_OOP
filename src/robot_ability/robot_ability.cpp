#include "robot_ability.hpp"
#include "robot.hpp"

void RobotAbility::SpendEnergy(Robot* owner) {
  owner->LoseEnergy(cost_);
}

bool RobotAbility::EnoughEnergy(Robot* owner) {
  return owner->EnoughEnergy(cost_);
}

int RobotAbility::GetCost() {
  return cost_;
}

int RobotAbility::GetLevel() {
  return level_;
}

void RobotAbility::IncreaseCost() {
  cost_++;
}

void RobotAbility::DecreaseCost() {
  if (cost_ != 0) {
    cost_--;
  }
}
void RobotAbility::UpgradeLevel() {
  level_++;
}
