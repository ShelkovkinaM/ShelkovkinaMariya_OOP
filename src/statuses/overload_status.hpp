#ifndef OVERLOAD_STATUS_H
#define OVERLOAD_STATUS_H
#include "status_interface.hpp"

class OverloadStatus : public StatusInterface {
   private:
  bool expired_ = false;

   public:
  StatusType GetType() override;
  bool IsExpired() override;
  void Extend(int value) override;
  void Affect(int value) override;
  int GetValue() override;
  StatusInterface* GetNewCopy() override;
};

#endif