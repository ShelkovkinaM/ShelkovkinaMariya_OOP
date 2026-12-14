#include "burning_status.hpp"

BurningStatus::BurningStatus(int length) : time_left_(length) {}

StatusType BurningStatus::GetType() {
  return StatusType::BURNING;
}

bool BurningStatus::IsExpired() {
  return time_left_ == 0;
}

void BurningStatus::Extend(int value) {
  time_left_ += value;
}

void BurningStatus::Affect(int value) {
  time_left_ -= value;
}

int BurningStatus::GetValue() {
  return time_left_;
}

StatusInterface* BurningStatus::GetNewCopy() {
  return new BurningStatus(time_left_);
}