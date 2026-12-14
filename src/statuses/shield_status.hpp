#ifndef SHIELD_STATUS_H
#define SHIELD_STATUS_H
#include "status_interface.hpp"

class ShieldStatus : public StatusInterface {
   private:
  int shield_value_ = 1;

   public:
  ShieldStatus() = default;
  ShieldStatus(int shield_value);
  StatusType GetType() override;
  bool IsExpired() override;
  void Extend(int value) override;
  void Affect(int value) override;
  int GetValue() override;
  StatusInterface* GetNewCopy() override;
};

#endif