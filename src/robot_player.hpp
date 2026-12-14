#ifndef ROBOT_PLAYER_H
#define ROBOT_PLAYER_H
#include "coordinates.hpp"
#include "robot.hpp"

class Player : public Robot {
   private:
  int vision_;
  AbilityFactory* ability_factory_;
  std::vector<StatusInterface*> inventory_;
  int additional_atack_;

   public:
  Player(int health_points, int attack, int energy, int experience_points,
         int x_value, int y_value, int speed_value, int vision_value,
         AbilityFactory* ability_factory);
  ~Player();

  bool IsPlayer() override;
  void AddNewStatus(StatusInterface* status) override;

  int GetVision();
  int GetAttackPoints() override;

  void SetNewAbility(RobotAbilityType ability_key);

  void SetCurrentAbilityIdByType(RobotAbilityType type);
  int FindAbilityIdByType(RobotAbilityType type);
  std::vector<int> GetAbilitiesInfo();
  std::vector<int> GetStatusesInfo();
  std::vector<int> GetInventoryInfo();
  void UseItem(StatusType type);
  void UpdateInventory();
  void UpdateBuffs();

  void ClearStatuses();
  void ResetForNewLevel();

  void AddInventoryItem(StatusInterface* item);

  void ResetEnergyOnly();
};
#endif