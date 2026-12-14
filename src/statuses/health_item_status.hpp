#ifndef HEALTH_ITEM_STATUS_H
#define HEALTH_ITEM_STATUS_H
#include "item_status.hpp"

class HealthItemStatus : public ItemStatus {
   private:
  int health_;

   public:
  HealthItemStatus(int health);
  StatusType GetType() override;
  int GetValue() override;
  StatusInterface* GetNewCopy() override;
};

#endif