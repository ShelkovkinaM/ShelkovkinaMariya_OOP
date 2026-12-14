#ifndef ENERGY_ITEM_STATUS_H
#define ENERGY_ITEM_STATUS_H
#include "item_status.hpp"

class EnergyItemStatus : public ItemStatus {
   private:
  int energy_;

   public:
  EnergyItemStatus(int energy);
  StatusType GetType() override;
  int GetValue() override;
  StatusInterface* GetNewCopy() override;
};

#endif