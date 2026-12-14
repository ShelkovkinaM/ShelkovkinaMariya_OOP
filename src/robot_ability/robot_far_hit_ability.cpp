#include "robot_far_hit_ability.hpp"
#include "burning_status.hpp"
#include "robot.hpp"

std::vector<Coordinates> FarHitAbility::ReturnPossibleCoords(
    Coordinates coordinates) {
  std::vector<Coordinates> res;
  for (int i = 1; i < radius_ + 1; i++) {
    res.push_back(coordinates + Coordinates(-1 * i, 0));
    res.push_back(coordinates + Coordinates(1 * i, 0));
    res.push_back(coordinates + Coordinates(0, 1 * i));
    res.push_back(coordinates + Coordinates(0, -1 * i));
  }
  return res;
}

void FarHitAbility::Use(Robot* owner, Coordinates chosen_coords,
                        std::vector<Coordinates> coordinates,
                        std::vector<Robot*> targets) {
  if (!EnoughEnergy(owner))
    return;
  if (coordinates.size() == 0)
    return;
  if (targets.size() == 0)
    return;
  Robot* target_robot = nullptr;
  for (int i = 0; i < targets.size(); i++) {
    if (targets[i]->GetPosition() == chosen_coords) {
      target_robot = targets[i];
      break;
    }
  }
  if (target_robot == nullptr)
    return;
  int basic_atack = owner->GetAttackPoints();
  owner->SetAttackPoints(basic_atack + atack_);
  owner->InteractWithOtherRobot(target_robot);
  target_robot->AddNewStatus(new BurningStatus(basic_atack));
  owner->SetAttackPoints(basic_atack);
  SpendEnergy(owner);
}

void FarHitAbility::Upgrade() {
  UpgradeLevel();
  atack_++;
  IncreaseCost();
}

RobotAbilityType FarHitAbility::GetType() {
  return RobotAbilityType::FAR_HIT;
}