#include "slowdown_status.hpp"

SlowdownStatus::SlowdownStatus(int time_left) : time_left_(time_left) {}

StatusType SlowdownStatus::GetType() {
  return StatusType::SLOWDOWN;
}

void SlowdownStatus::Extend(int value) {
  time_left_ += value;
}

bool SlowdownStatus::IsExpired() {
  return time_left_ == 0;
}

void SlowdownStatus::Affect(int value) {
  time_left_ -= value;
}

int SlowdownStatus::GetValue() {
  return time_left_;
}

StatusInterface* SlowdownStatus::GetNewCopy() {
  return new SlowdownStatus(time_left_);
}