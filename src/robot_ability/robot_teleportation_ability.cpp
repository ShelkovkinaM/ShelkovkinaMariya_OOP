#include "robot_teleportation_ability.hpp"
#include "robot.hpp"

std::vector<Coordinates> TeleportationAbility::ReturnPossibleCoords(
    Coordinates coordinates) {
  std::vector<Coordinates> res;
  for (int x = coordinates.GetX() - radius_; x <= coordinates.GetX() + radius_;
       x++) {
    for (int y = coordinates.GetY() - radius_;
         y <= coordinates.GetY() + radius_; y++) {
      if (((x - coordinates.GetX()) * (x - coordinates.GetX())) +
              ((y - coordinates.GetY()) * (y - coordinates.GetY())) <=
          (radius_ * radius_)) {
        res.push_back(Coordinates(x, y));
      }
    }
  }
  return res;
}

void TeleportationAbility::Use(Robot* owner, Coordinates chosen_coords,
                               std::vector<Coordinates> coordinates,
                               std::vector<Robot*> targets) {
  if (!EnoughEnergy(owner))
    return;
  if (coordinates.size() == 0)
    return;
  bool possible_teleportation = false;
  for (int i = 0; i < coordinates.size(); i++) {
    if (chosen_coords == coordinates[i])
      possible_teleportation = true;
  }
  for (int i = 0; i < targets.size(); i++) {
    if (chosen_coords == targets[i]->GetPosition())
      possible_teleportation = false;
  }
  if (!possible_teleportation)
    return;
  owner->MoveToCoordinates(chosen_coords);
  SpendEnergy(owner);
}

void TeleportationAbility::Upgrade() {
  UpgradeLevel();
  if (cur_level_ <= max_level_) {
    DecreaseCost();
    cur_level_++;
  }
}

RobotAbilityType TeleportationAbility::GetType() {
  return RobotAbilityType::TELEPORTATION;
}