#include "health_item_status.hpp"

HealthItemStatus::HealthItemStatus(int health) {
  health_ = health;
}

StatusType HealthItemStatus::GetType() {
  return StatusType::HEALTH_ITEM;
}

int HealthItemStatus::GetValue() {
  return health_;
}

StatusInterface* HealthItemStatus::GetNewCopy() {
  return new HealthItemStatus(health_);
}