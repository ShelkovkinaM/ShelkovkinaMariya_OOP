#ifndef ATACK_ITEM_STATUS_H
#define ATACK_ITEM_STATUS_H
#include "item_status.hpp"

class AtackItemStatus : public ItemStatus {
   private:
  int atack_;

   public:
  AtackItemStatus(int atack);
  StatusType GetType() override;
  int GetValue() override;
  StatusInterface* GetNewCopy() override;
};

#endif