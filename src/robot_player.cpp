#include "robot_player.hpp"

Player::Player(int health_points, int attack, int energy, int experience_points,
               int x_value, int y_value, int speed_value, int vision_value,
               AbilityFactory* ability_factory)
    : Robot(health_points, attack, energy, experience_points, 1, x_value,
            y_value, speed_value, ability_factory),
      vision_(vision_value),
      ability_factory_(ability_factory),
      additional_atack_(0) {
  abilities_.pop_back();
};

Player::~Player() {
  for (int i = inventory_.size() - 1; i >= 0; i--) {
    delete inventory_[i];
  }
}

bool Player::IsPlayer() {
  return true;
}

void Player::AddNewStatus(StatusInterface* status) {
  if (status == nullptr)
    return;
  StatusType status_type = status->GetType();
  if (status_type == StatusType::HEALTH_ITEM ||
      status_type == StatusType::ENERGY_ITEM ||
      status_type == StatusType::ATACK_ITEM) {
    inventory_.push_back(status);
    return;
  }
  int status_id = FindStatusIdByType(status_type);
  if (status_id == -1) {
    statuses_.push_back(status);
  } else {
    statuses_[status_id]->Extend(status->GetValue());
    delete status;
  }
}

int Player::GetVision() {
  return vision_;
};

int Player::GetAttackPoints() {
  return attack_points_ + additional_atack_;
}

void Player::SetNewAbility(RobotAbilityType ability_key) {
  for (int i = 0; i < abilities_.size(); i++) {
    if (abilities_[i]->GetType() == ability_key) {
      abilities_[i]->Upgrade();
      return;
    }
  }
  abilities_.push_back(ability_factory_->CreateAbility(ability_key));
}

void Player::SetCurrentAbilityIdByType(RobotAbilityType type) {
  current_ability_id = FindAbilityIdByType(type);
}

int Player::FindAbilityIdByType(RobotAbilityType type) {
  for (int i = 0; i < abilities_.size(); i++) {
    if (abilities_[i]->GetType() == type)
      return i;
  }
  return -1;
}

std::vector<int> Player::GetStatusesInfo() {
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

std::vector<int> Player::GetAbilitiesInfo() {
  std::vector<int> res;
  for (int i = 0; i < 4; i++) {
    if (FindAbilityIdByType(static_cast<RobotAbilityType>(i)) != -1) {
      res.push_back(1);
    } else {
      res.push_back(0);
    }
  }
  return res;
}

std::vector<int> Player::GetInventoryInfo() {
  std::vector<int> res = {0, 0, 0};
  for (int i = 0; i < inventory_.size(); i++) {
    StatusInterface* item = inventory_[i];
    int id;
    StatusType type = item->GetType();
    if (type == StatusType::HEALTH_ITEM) {
      id = 0;
    } else if (type == StatusType::ENERGY_ITEM) {
      id = 1;
    } else {
      id = 2;
    }
    res[id] += 1;
  }
  return res;
}

void Player::UseItem(StatusType type) {
  for (int i = inventory_.size() - 1; i >= 0; i--) {
    if (inventory_[i]->GetType() == type) {
      if (type == StatusType::HEALTH_ITEM) {
        TakeHeal(inventory_[i]->GetValue());
      } else if (type == StatusType::ENERGY_ITEM) {
        GatherEnergy(inventory_[i]->GetValue());
      } else {
        additional_atack_ = inventory_[i]->GetValue();
      }
      inventory_[i]->Affect(1);
      break;
    }
  }
  UpdateInventory();
}

void Player::UpdateInventory() {
  for (int i = inventory_.size() - 1; i >= 0; i--) {
    if (inventory_[i]->IsExpired()) {
      delete inventory_[i];
      inventory_.erase(inventory_.begin() + i);
    }
  }
}

void Player::UpdateBuffs() {
  additional_atack_ = 0;
}

void Player::ClearStatuses() {
  for (int i = statuses_.size() - 1; i >= 0; i--) {
    delete statuses_[i];
  }
  statuses_.clear();
}

void Player::ResetForNewLevel() {
  current_energy_ = max_energy_;
}

void Player::AddInventoryItem(StatusInterface* item) {
  if (item)
    inventory_.push_back(item);
}

void Player::ResetEnergyOnly() {
  current_energy_ = max_energy_;
}