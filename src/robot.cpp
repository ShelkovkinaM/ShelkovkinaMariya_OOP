#include "robot.hpp"
#include <QDebug>
#include <iostream>
#include <random>
#include <stdexcept>
#include "constants.hpp"

Robot::Robot(int health_points, int attack, int energy, int experience_points,
             bool friendliness_value, int x_value, int y_value, int speed_value,
             AbilityFactory* ability_factory)
    : current_health_points_{health_points},
      max_health_points_{health_points},
      attack_points_{attack},
      current_energy_{energy},
      max_energy_{energy},
      current_experience_points_{0},
      level_up_experience_points_{experience_points},
      is_friendly_{friendliness_value},
      level_{1},
      position_(x_value, y_value),
      speed_(speed_value),
      current_ability_id(0),
      leveled_up(false) {
  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_int_distribution<int> d(
      static_cast<int>(RobotAbilityType::HEAL),
      static_cast<int>(RobotAbilityType::TELEPORTATION));
  RobotAbilityType ability_key = static_cast<RobotAbilityType>(d(gen));
  abilities_.push_back(ability_factory->CreateAbility(ability_key));
};

Robot::~Robot() {
  for (int i = abilities_.size() - 1; i >= 0; i--) {
    delete abilities_[i];
  }
  for (int i = statuses_.size() - 1; i >= 0; i--) {
    delete statuses_[i];
  }
}

bool Robot::IsPlayer() {
  return false;
}

void Robot::SetMaxHealthPoints(int health_points) {
  if (health_points <= 0) {
    throw std::invalid_argument("Invalid health value.");
  }
  max_health_points_ = health_points;
};

void Robot::SetAttackPoints(int attack) {
  if (attack <= 0) {
    throw std::invalid_argument("Invalid attack value.");
  }
  attack_points_ = attack;
};

void Robot::SetMaxEnergy(int energy) {
  if (energy <= 0) {
    throw std::invalid_argument("Invalid energy value.");
  }
  max_energy_ = energy;
};

void Robot::SetLevelUpExperiencePoints(int experience_points) {
  if (experience_points <= 0) {
    throw std::invalid_argument("Invalid experience points value.");
  }
  level_up_experience_points_ = experience_points;
};

void Robot::SetSpeed(int speed_value) {
  speed_ = speed_value;
};

int Robot::GetCurrentHealthPoints() {
  return current_health_points_;
};

int Robot::GetMaxHealthPoints() {
  return max_health_points_;
};

int Robot::GetAttackPoints() {
  return attack_points_;
};

int Robot::GetCurrentEnergy() {
  return current_energy_;
};

int Robot::GetMaxEnergy() {
  return max_energy_;
};

int Robot::GetCurrentExperiencePoints() {
  return current_experience_points_;
};

int Robot::GetLevelUpExperiencePoints() {
  return level_up_experience_points_;
};

int Robot::GetLevel() {
  return level_;
};

bool Robot::GetFriendliness() {
  return is_friendly_;
};

Coordinates Robot::GetPosition() {
  return position_;
};

int Robot::GetSpeed() {
  return speed_;
};

void Robot::TakeDamage(int damage) {
  int shield_id = FindStatusIdByType(StatusType::SHIELD);
  if (damage <= 0) {
    throw std::invalid_argument("Invalid damage value.");
  }
  if (shield_id != -1) {
    if (damage > statuses_[shield_id]->GetValue()) {
      int diff = damage - statuses_[shield_id]->GetValue();
      current_health_points_ -= diff;
    }
    UpdateStatuses(shield_id, damage);

  } else {
    current_health_points_ -= damage;
  }
};

void Robot::TakeHeal(int heal) {
  if (heal <= 0) {
    throw std::invalid_argument("Invalid heal value.");
  }
  if (current_health_points_ + heal <= max_health_points_)
    current_health_points_ += heal;
};

bool Robot::EnoughEnergy(int enegry_value) {
  return current_energy_ - enegry_value >= 0;
}

void Robot::LoseEnergy(int enegry_value) {
  if (!EnoughEnergy(enegry_value)) {
    throw std::invalid_argument("Invalid energy value.");
  }
  current_energy_ -= enegry_value;
};

void Robot::GatherEnergy(int enegry_value) {
  current_energy_ += enegry_value;
  if (current_energy_ >= max_energy_) {
    current_energy_ = max_energy_;
  }
};

void Robot::TakeExperiencePoints(int experience_points) {
  if (experience_points <= 0) {
    throw std::invalid_argument("Invalid experience points value.");
  }
  current_experience_points_ += experience_points;
  if (current_experience_points_ >= level_up_experience_points_) {
    LevelUp();
  }
};

void Robot::LevelUp() {
  current_experience_points_ =
      current_experience_points_ % level_up_experience_points_;
  level_ += 1;
  max_health_points_ *= 2;
  max_energy_ *= 2;
  level_up_experience_points_ *= 2;
  attack_points_ *= 2;
  leveled_up = true;
};

void Robot::InteractWithOtherRobot(Robot* other_robot) {
  if (EnoughEnergy(1)) {
    if (other_robot->GetFriendliness() == this->GetFriendliness()) {
      TakeHeal(other_robot->GetAttackPoints());
    } else {
      other_robot->TakeDamage(this->GetAttackPoints());
      if (other_robot->GetCurrentHealthPoints() <= 0) {
        TakeExperiencePoints(other_robot->GetLevel());
      }
    }
  }
  UseBurningStatus();
};

void Robot::MoveLeft(int value) {
  position_.ReduceX(value);
};

void Robot::MoveRight(int value) {
  position_.IncreaseX(value);
};

void Robot::MoveUp(int value) {
  position_.ReduceY(value);
};

void Robot::MoveDown(int value) {
  position_.IncreaseY(value);
};

void Robot::MoveToCoordinates(Coordinates coordinates) {
  int slowdown_id = FindStatusIdByType(StatusType::SLOWDOWN);
  if (slowdown_id != -1) {
    UpdateStatuses(slowdown_id, 1);
  } else {
    position_ = coordinates;
    GatherEnergy(1);
  }
  UseBurningStatus();
}

void Robot::UseAbility(Coordinates chosen_coords,
                       std::vector<Coordinates> coordinates,
                       std::vector<Robot*> targets) {
  int overload_id = FindStatusIdByType(StatusType::OVERLOAD);
  if (overload_id != -1) {
    UpdateStatuses(overload_id, 0);
  } else {
    abilities_[current_ability_id]->Use(this, chosen_coords, coordinates,
                                        targets);
  }
}

void Robot::UpgradeAbility() {
  abilities_[current_ability_id]->Upgrade();
}

bool Robot::EnoughEnergyForAbility() {
  return EnoughEnergy(abilities_[current_ability_id]->GetCost());
}

std::vector<Coordinates> Robot::ReturnPossibleAbilityCoords() {
  return abilities_[current_ability_id]->ReturnPossibleCoords(GetPosition());
}

int Robot::GetCurrentAbilityId() {
  return current_ability_id;
}

bool Robot::IsLeveledUp() {
  return leveled_up;
}

void Robot::UpdateLevelUp() {
  leveled_up = false;
}

int Robot::FindStatusIdByType(StatusType type) {
  for (int i = statuses_.size() - 1; i >= 0; i--) {
    if (statuses_[i]->GetType() == type)
      return i;
  }
  return -1;
}

void Robot::AddNewStatus(StatusInterface* status) {
  int status_id = FindStatusIdByType(status->GetType());
  if (status_id == -1) {
    statuses_.push_back(status);
  } else {
    statuses_[status_id]->Extend(status->GetValue());
  }
}

void Robot::UpdateStatuses(int status_id, int value) {
  statuses_[status_id]->Affect(value);
  if (statuses_[status_id]->IsExpired()) {
    delete statuses_[status_id];
    statuses_.erase(statuses_.begin() + status_id);
  }
}

void Robot::UseBurningStatus() {
  int burning_id = FindStatusIdByType(StatusType::BURNING);
  if (burning_id != -1) {
    this->TakeDamage(1);
    burning_id = FindStatusIdByType(StatusType::BURNING);
    UpdateStatuses(burning_id, 1);
  }
}

void Robot::ApplyStatuses(std::vector<StatusInterface*> statuses) {
  for (int i = 0; i < statuses.size(); i++) {
    AddNewStatus(statuses[i]);
  }
}

std::vector<int> Robot::GetStatusesInfo() {
  std::vector<int> res;
  for (int i = 0; i < 4; i++) {
    int status_id = FindStatusIdByType(static_cast<StatusType>(i));
    if (status_id != -1) {
      res.push_back(statuses_[status_id]->GetValue());
    } else {
      res.push_back(0);
    }
  }
  return res;
}

std::vector<int> Robot::GetAbilityLevels() {
  std::vector<int> res;
  for (int i = 0; i < 4; i++) {
    int id = -1;
    for (int j = 0; j < abilities_.size(); j++) {
      if (abilities_[j]->GetType() == static_cast<RobotAbilityType>(i)) {
        id = j;
        break;
      }
    }

    if (id != -1) {
      res.push_back(abilities_[id]->GetLevel());
    } else {
      res.push_back(0);
    }
  }
  return res;
}

void Robot::AddAbility(RobotAbilityInterface* ability) {
  if (ability) {
    abilities_.push_back(ability);
  }
}