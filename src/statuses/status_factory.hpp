#ifndef STATUS_FACTORY_H
#define STATUS_FACTORY_H
#include <vector>
#include "constants.hpp"
#include "status_interface.hpp"

class StatusFactory {
   public:
  StatusFactory() = default;
  StatusInterface* CreateStatus(StatusType key, int value = 0);
  StatusInterface* GenerateOneRandomStatus();
  StatusInterface* GenerateOneRandomItemStatus();
  std::vector<StatusInterface*> GenerateRandomStatuses();
  std::vector<StatusInterface*> GenerateRandomItemStatuses();
};

#endif