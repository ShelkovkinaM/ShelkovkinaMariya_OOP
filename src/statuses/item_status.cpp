#include "item_status.hpp"

bool ItemStatus::IsExpired() {
  return time_left_ <= 0;
}
void ItemStatus::Extend(int value) {
  return;
}
void ItemStatus::Affect(int value) {
  time_left_ -= value;
}