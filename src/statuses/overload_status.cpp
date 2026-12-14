#include "overload_status.hpp"

StatusType OverloadStatus::GetType() {
  return StatusType::OVERLOAD;
}

bool OverloadStatus::IsExpired() {
  return expired_;
}

void OverloadStatus::Extend(int value) {
  return;
}

void OverloadStatus::Affect(int value) {
  expired_ = true;
}

int OverloadStatus::GetValue() {
  return expired_ ? 0 : 1;
}

StatusInterface* OverloadStatus::GetNewCopy() {
  return new OverloadStatus();
}