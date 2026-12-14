#include "atack_item_status.hpp"

AtackItemStatus::AtackItemStatus(int atack) {
  atack_ = atack;
}

StatusType AtackItemStatus::GetType() {
  return StatusType::ATACK_ITEM;
}

int AtackItemStatus::GetValue() {
  return atack_;
}

StatusInterface* AtackItemStatus::GetNewCopy() {
  return new AtackItemStatus(atack_);
}