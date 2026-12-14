#ifndef ITEM_STATUS_H
#define ITEM_STATUS_H
#include "status_interface.hpp"

class ItemStatus : public StatusInterface {
   protected:
  int time_left_ = 1;

   public:
  bool IsExpired() override final;
  void Extend(int value) override final;
  void Affect(int value) override final;
};

#endif