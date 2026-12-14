#ifndef BURNING_STATUS_H
#define BURNING_STATUS_H
#include "status_interface.hpp"

class BurningStatus : public StatusInterface {
   private:
  int time_left_;

   public:
  BurningStatus(int length);
  StatusType GetType() override;
  bool IsExpired() override;
  void Extend(int value) override;
  void Affect(int value) override;
  int GetValue() override;
  StatusInterface* GetNewCopy() override;
};

#endif