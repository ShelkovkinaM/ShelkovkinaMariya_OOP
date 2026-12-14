#ifndef STATUS_INTERFACE_H
#define STATUS_INTERFACE_H
#include "constants.hpp"

class StatusInterface {
   public:
  virtual ~StatusInterface() = default;
  virtual StatusType GetType() = 0;
  virtual bool IsExpired() = 0;
  virtual void Extend(int value) = 0;
  virtual void Affect(int value) = 0;
  virtual int GetValue() = 0;
  virtual StatusInterface* GetNewCopy() = 0;
};

#endif