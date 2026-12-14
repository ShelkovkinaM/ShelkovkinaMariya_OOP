#include "status_factory.hpp"
#include <random>
#include "atack_item_status.hpp"
#include "burning_status.hpp"
#include "energy_item_status.hpp"
#include "health_item_status.hpp"
#include "overload_status.hpp"
#include "shield_status.hpp"
#include "slowdown_status.hpp"

StatusInterface* StatusFactory::CreateStatus(StatusType key, int value) {
  switch (key) {
    case StatusType::BURNING:
      return new BurningStatus(value);
    case StatusType::OVERLOAD:
      return new OverloadStatus();
    case StatusType::SHIELD:
      return new ShieldStatus();
    case StatusType::SLOWDOWN:
      return new SlowdownStatus();
    case StatusType::HEALTH_ITEM:
      return new HealthItemStatus(value);
    case StatusType::ENERGY_ITEM:
      return new EnergyItemStatus(value);
    case StatusType::ATACK_ITEM:
      return new AtackItemStatus(value);
  }
  return nullptr;
}

StatusInterface* StatusFactory::GenerateOneRandomStatus() {
  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_int_distribution<int> status_dist(0, 3);
  std::uniform_int_distribution<int> value_dist(1, 3);
  return CreateStatus(static_cast<StatusType>(status_dist(gen)),
                      value_dist(gen));
}

StatusInterface* StatusFactory::GenerateOneRandomItemStatus() {
  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_int_distribution<int> status_dist(4, 6);
  std::uniform_int_distribution<int> value_dist(1, 2);
  return CreateStatus(static_cast<StatusType>(status_dist(gen)),
                      value_dist(gen));
}

std::vector<StatusInterface*> StatusFactory::GenerateRandomStatuses() {
  std::random_device rd;
  std::mt19937 gen(rd());
  std::discrete_distribution<int> status_dist({90, 7, 3});
  std::vector<StatusInterface*> res;
  int max_statuses = status_dist(gen);
  for (int i = 0; i <= max_statuses; i++) {
    res.push_back(GenerateOneRandomStatus());
  }
  return res;
}

std::vector<StatusInterface*> StatusFactory::GenerateRandomItemStatuses() {
  std::random_device rd;
  std::mt19937 gen(rd());
  std::discrete_distribution<int> status_dist({90, 7, 3});
  std::vector<StatusInterface*> res;
  int max_statuses = status_dist(gen);
  for (int i = 0; i <= max_statuses; i++) {
    res.push_back(GenerateOneRandomItemStatus());
  }
  return res;
}