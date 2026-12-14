#include "robot_round_hit_ability.hpp"
#include "overload_status.hpp"
#include "robot.hpp"

std::vector<Coordinates> RoundHitAbility::ReturnPossibleCoords(
    Coordinates coordinates) {
  std::vector<Coordinates> res;
  res.push_back(coordinates + Coordinates(-1, 0));
  res.push_back(coordinates + Coordinates(1, 0));
  res.push_back(coordinates + Coordinates(0, 1));
  res.push_back(coordinates + Coordinates(0, -1));

  res.push_back(coordinates + Coordinates(-1, -1));
  res.push_back(coordinates + Coordinates(1, -1));
  res.push_back(coordinates + Coordinates(1, 1));
  res.push_back(coordinates + Coordinates(-1, 1));

  return res;
}

void RoundHitAbility::Use(Robot* owner, Coordinates chosen_coords,
                          std::vector<Coordinates> coordinates,
                          std::vector<Robot*> targets) {
  if (!EnoughEnergy(owner))
    return;
  if (targets.size() == 0)
    return;
  bool chosen_coords_in_coordinates = false;
  for (int i = 0; i < coordinates.size(); i++) {
    if (chosen_coords == coordinates[i])
      chosen_coords_in_coordinates = true;
  }
  if (!chosen_coords_in_coordinates)
    return;
  for (int i = 0; i < targets.size(); i++) {
    owner->InteractWithOtherRobot(targets[i]);
    targets[i]->AddNewStatus(new OverloadStatus());
  }
  SpendEnergy(owner);
}

void RoundHitAbility::Upgrade() {
  UpgradeLevel();
  radius_ += 1;
  IncreaseCost();
}

RobotAbilityType RoundHitAbility::GetType() {
  return RobotAbilityType::ROUND_HIT;
}