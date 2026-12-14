#include "energy_item_status.hpp"

EnergyItemStatus::EnergyItemStatus(int energy) {
  energy_ = energy;
}

StatusType EnergyItemStatus::GetType() {
  return StatusType::ENERGY_ITEM;
}

int EnergyItemStatus::GetValue() {
  return energy_;
}

StatusInterface* EnergyItemStatus::GetNewCopy() {
  return new EnergyItemStatus(energy_);
}