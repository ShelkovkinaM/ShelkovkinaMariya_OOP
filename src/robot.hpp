#ifndef ROBOT_H
#define ROBOT_H
#include "coordinates.hpp"
#include "robot_ability_factory.hpp"
#include "status_interface.hpp"

class Robot {
   protected:
  int current_health_points_;
  int max_health_points_;

  int attack_points_;

  int current_energy_;
  int max_energy_;

  int current_experience_points_;
  int level_up_experience_points_;

  bool is_friendly_;
  int level_;

  Coordinates position_;

  int speed_;

  std::vector<RobotAbilityInterface*> abilities_;

  int current_ability_id;
  bool leveled_up;

  std::vector<StatusInterface*> statuses_;

  void MoveLeft(int value);
  void MoveRight(int value);
  void MoveUp(int value);
  void MoveDown(int value);

   public:
  Robot(int health_points, int attack, int energy, int experience_points,
        bool friendliness_value, int x_value, int y_value, int speed_value,
        AbilityFactory* ability_factory);
  ~Robot();

  virtual bool IsPlayer();

  void SetMaxHealthPoints(int health_points);
  void SetAttackPoints(int attack);
  void SetMaxEnergy(int energy);
  void SetLevelUpExperiencePoints(int experience_points);
  void SetSpeed(int speed_value);

  int GetCurrentHealthPoints();
  int GetMaxHealthPoints();
  virtual int GetAttackPoints();
  int GetCurrentEnergy();
  int GetMaxEnergy();
  int GetCurrentExperiencePoints();
  int GetLevelUpExperiencePoints();
  int GetLevel();
  bool GetFriendliness();
  Coordinates GetPosition();
  int GetSpeed();

  void TakeDamage(int damage);
  void TakeHeal(int heal);
  void TakeExperiencePoints(int experience_points);
  bool EnoughEnergy(int enegry_value);
  void LoseEnergy(int enegry_value);
  void GatherEnergy(int enegry_value);
  void LevelUp();

  void InteractWithOtherRobot(Robot* other_robot);

  void MoveToCoordinates(Coordinates coordinates);

  void UseAbility(Coordinates chosen_coords,
                  std::vector<Coordinates> coordinates,
                  std::vector<Robot*> targets);
  std::vector<Coordinates> ReturnPossibleAbilityCoords();
  void UpgradeAbility();
  bool EnoughEnergyForAbility();
  int GetCurrentAbilityId();
  bool IsLeveledUp();
  void UpdateLevelUp();
  int FindStatusIdByType(StatusType type);
  virtual void AddNewStatus(StatusInterface* status);
  void UpdateStatuses(int status_id, int value);
  void UseBurningStatus();
  void ApplyStatuses(std::vector<StatusInterface*> statuses);

  virtual std::vector<int> GetStatusesInfo();

  std::vector<int> GetAbilityLevels();

  void AddAbility(RobotAbilityInterface* ability);
};
#endif