#include "shield_status.hpp"

ShieldStatus::ShieldStatus(int shield_value) : shield_value_(shield_value) {}

StatusType ShieldStatus::GetType() {
  return StatusType::SHIELD;
}

bool ShieldStatus::IsExpired() {
  return shield_value_ <= 0;
}

void ShieldStatus::Extend(int value) {
  shield_value_ += value;
}

void ShieldStatus::Affect(int value) {
  shield_value_ -= value;
}

int ShieldStatus::GetValue() {
  return shield_value_;
}

StatusInterface* ShieldStatus::GetNewCopy() {
  return new ShieldStatus(shield_value_);
}