#ifndef SLOWDOWN_STATUS_H
#define SLOWDOWN_STATUS_H
#include "status_interface.hpp"

class SlowdownStatus : public StatusInterface {
   private:
  int time_left_ = 1;

   public:
  SlowdownStatus() = default;
  SlowdownStatus(int time_left);
  StatusType GetType() override;
  bool IsExpired() override;
  void Extend(int value) override;
  void Affect(int value) override;
  int GetValue() override;
  StatusInterface* GetNewCopy() override;
};

#endif