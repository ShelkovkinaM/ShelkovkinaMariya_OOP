#ifndef GAMEMODEL_H
#define GAMEMODEL_H

#include <iostream>
#include <string>
#include <vector>
#include "factory.hpp"
#include "field.hpp"
#include "level_generation/level.hpp"
#include "logger.hpp"
#include "robot.hpp"
#include "robot_player.hpp"

class GameModel {
   private:
  Player* player_ = nullptr;
  Field* game_field_ = nullptr;
  Factory* factory_ = nullptr;
  std::vector<Robot*> robots_;
  int timer_;
  Logger* logger_;

  DifficultyModifiers modifiers_;
  bool keep_statuses_between_levels_ = false;

  void FactoryMove();

  bool using_ability;

  bool game_over_;
  bool win_;

   public:
  GameModel(Logger* logger);
  ~GameModel();

  bool TryToMove(Robot* robot, Coordinates target_coordinates);
  bool CoordinatesInRobotsArea(Robot* robot, Coordinates coordinates);
  bool IsInFieldOfPlayersView(Player* player, Coordinates coordinates);
  int RobotInCell(Coordinates coordinates);

  void KillRobots();
  bool IsGameOver();
  bool GetWin();

  bool GetUsingAbility();

  std::vector<Coordinates> GetPossibleAbilityCoordinates(
      std::vector<Coordinates> ability_coordinates);
  std::vector<Robot*> GetPossibleAbilityRobots(
      std::vector<Coordinates> ability_coordinates);
  void RobotsAbilityUse(Robot* robot);
  bool GameMove(int x, int y);
  bool GameAbilityMove(int x, int y);

  int GetRobotsSize();

  int GetFieldWidth();
  int GetFieldHeight();
  std::vector<std::vector<int>> GetFieldCellsCrossabilities();
  std::vector<std::vector<int>> GetFieldCellsDifficulties();

  int GetPlayersCurrentHealthPoints();
  int GetPlayersMaxHealthPoints();
  int GetPlayersCurrentEnergy();
  int GetPlayersMaxEnergy();
  int GetPlayersCurrentExperiencePoints();
  int GetPlayersLevelUpExperiencePoints();
  int GetPlayersLevel();
  int GetPlayersAttackPoints();
  std::vector<Coordinates> GetPlayersPossibleAbilityCoordinates();
  bool IsPlayerLeveledUp();
  void UpdatePlayerLevel();
  std::vector<int> GetPlayerAbilitiesInfo();
  std::vector<int> GetPlayerStatusesInfo();
  std::vector<int> GetPlayerItemsInfo();

  Coordinates GetPlayersPosition();
  void SetPlayerNewAbility(RobotAbilityType ability_key);
  std::vector<Coordinates> GetFactoryCoordinates();

  std::vector<Coordinates> GetCoordinatesToHighlight();
  std::vector<Coordinates> GetCoordinatesWithRobotsWithFriendliness(
      int friendliness);
  void SetCoordinatesVisibility();
  void ClearCoordinatesVisibility();
  std::vector<Coordinates> GetCoordinatesVisibility(bool visibility);

  void SetUsingAbility(bool value);
  void SetPlayersAbilityIdByType(RobotAbilityType type);

  std::vector<Coordinates> GetCellsToDisplay(DisplayType type);

  void PlayerUseItem(StatusType type);

  void LoadLevel(Level& level);
  void SetPlayer(Player* player);

  void Reset();

  std::vector<int> GetPlayerAbilityLevels();
  Robot* GetRobotByIndex(int id);
  void ClearRobots();
  void AddRobot(Robot* robot);
  Player* GetPlayer();
  int GetFactoryTimer();
  Coordinates GetFactoryLeftUpCoordinates();
  void SetLoadedState(Field* field, Factory* factory, Player* player,
                      std::vector<Robot*> robots, int factory_timer);

  void SetModifiers(DifficultyModifiers modifiers);
};
#endif