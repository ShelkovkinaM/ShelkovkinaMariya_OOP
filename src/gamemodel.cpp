#include "gamemodel.hpp"
#include <QDebug>
#include <iostream>
#include <random>
#include <stdexcept>
#include "constants.hpp"

GameModel::GameModel(Logger* logger)
    : game_over_(false),
      win_(false),
      logger_(logger),
      timer_(0),
      using_ability(false) {};

GameModel::~GameModel() {
  delete player_;
  ClearRobots();
}

bool GameModel::CoordinatesInRobotsArea(Robot* robot, Coordinates coordinates) {

  if (robot->GetPosition() == coordinates)
    return false;
  Coordinates from = robot->GetPosition();
  int speed = robot->GetSpeed();
  int x_difference = coordinates.GetX() - from.GetX();
  int y_difference = coordinates.GetY() - from.GetY();
  int abs_x_difference = std::abs(x_difference);
  int abs_y_difference = std::abs(y_difference);

  if (abs_x_difference + abs_y_difference == 0)
    return false;
  if (abs_x_difference != 0 && abs_y_difference != 0)
    return false;
  if (abs_x_difference + abs_y_difference > robot->GetSpeed())
    return false;
  int step_x;
  int step_y;

  if (x_difference > 0)
    step_x = 1;
  else if (x_difference < 0)
    step_x = -1;
  else
    step_x = 0;
  if (y_difference > 0)
    step_y = 1;
  else if (y_difference < 0)
    step_y = -1;
  else
    step_y = 0;

  int x = from.GetX() + step_x;
  int y = from.GetY() + step_y;
  int spent = 0;

  while (x != coordinates.GetX() || y != coordinates.GetY()) {
    Coordinates coords(x, y);
    if (!game_field_->IsAllowedToMoveToCell(coords))
      return false;
    if (RobotInCell(coords) != NOTHING)
      return false;

    spent += game_field_->GetCellDifficulty(coords);
    if (spent >= robot->GetSpeed())
      return false;

    x += step_x;
    y += step_y;
  }

  int target_difficulty = game_field_->GetCellDifficulty(coordinates);
  if (spent + target_difficulty > robot->GetSpeed())
    return false;
  return true;
}

bool GameModel::IsInFieldOfPlayersView(Player* player,
                                       Coordinates coordinates) {
  Coordinates from = player->GetPosition();
  int view = player->GetVision();
  int x_difference = coordinates.GetX() - from.GetX();
  int y_difference = coordinates.GetY() - from.GetY();
  return x_difference * x_difference + y_difference * y_difference <=
         view * view;
}

int GameModel::RobotInCell(Coordinates coordinates) {
  if (player_->GetPosition() == coordinates)
    return GAMEPLAYER;
  for (int i = 0; i < robots_.size(); i++) {
    if (robots_[i]->GetPosition() == coordinates)
      return i;
  }
  return NOTHING;
}

bool GameModel::TryToMove(Robot* robot, Coordinates target_coordinates) {
  if (game_field_->IsAllowedToMoveToCell(target_coordinates) &&
      CoordinatesInRobotsArea(robot, target_coordinates)) {
    int robot_id = RobotInCell(target_coordinates);
    if (robot_id == GAMEPLAYER) {
      robot->InteractWithOtherRobot(player_);
    } else if (robot_id != NOTHING) {
      robot->InteractWithOtherRobot(robots_[robot_id]);
      logger_->AddMessage(
          "Robot HP: " +
          std::to_string(robots_[robot_id]->GetCurrentHealthPoints()) + " / " +
          std::to_string(robots_[robot_id]->GetMaxHealthPoints()));
      if (robot->IsPlayer()) {
        player_->UpdateBuffs();
      }
    } else {
      robot->MoveToCoordinates(target_coordinates);
      robot->ApplyStatuses(
          game_field_->FindCellByCoordinates(robot->GetPosition())
              .ApplyStatuses());
      if (robot->IsPlayer()) {
        robot->ApplyStatuses(
            game_field_->FindCellByCoordinates(robot->GetPosition())
                .GiveItems());
      }
    }
    return true;
  } else
    return false;
}

void GameModel::KillRobots() {
  std::vector<int> ids_to_delete;
  for (int i = 0; i < robots_.size(); i++) {
    if (robots_[i]->GetCurrentHealthPoints() <= 0) {
      ids_to_delete.push_back(i);
      logger_->AddMessage(
          "Robot at " + std::to_string(robots_[i]->GetPosition().GetX()) + "." +
          std::to_string(robots_[i]->GetPosition().GetY()) + " is dead.");
    }
  }
  for (int i = ids_to_delete.size() - 1; i >= 0; i--) {
    delete *(robots_.begin() + ids_to_delete[i]);
    robots_.erase(robots_.begin() + ids_to_delete[i]);
  }
};

bool GameModel::IsGameOver() {
  if (player_->GetCurrentHealthPoints() <= 0) {
    win_ = false;
    game_over_ = true;
  }
  bool flag = false;
  for (int i = 0; i < robots_.size(); i++) {
    if (robots_[i]->GetFriendliness() == false)
      flag = true;
  }
  if (!flag) {
    win_ = true;
    game_over_ = true;
  }
  return game_over_;
}

bool GameModel::GetWin() {
  return win_;
};

bool GameModel::GetUsingAbility() {
  return using_ability;
};

std::vector<Coordinates> GameModel::GetPossibleAbilityCoordinates(
    std::vector<Coordinates> ability_coordinates) {
  std::vector<Coordinates> res;
  for (int k = 0; k < ability_coordinates.size(); k++) {
    if (game_field_->IsAllowedToMoveToCell(ability_coordinates[k])) {
      res.push_back(ability_coordinates[k]);
    }
  }
  return res;
}

std::vector<Robot*> GameModel::GetPossibleAbilityRobots(
    std::vector<Coordinates> ability_coordinates) {
  std::vector<Robot*> res;
  for (int k = 0; k < ability_coordinates.size(); k++) {
    int robot_id = RobotInCell(ability_coordinates[k]);
    if (game_field_->IsAllowedToMoveToCell(ability_coordinates[k]) &&
        robot_id != NOTHING) {
      if (robot_id == GAMEPLAYER) {
        res.push_back(player_);
      } else {
        res.push_back(robots_[robot_id]);
      }
    }
  }
  return res;
}

void GameModel::RobotsAbilityUse(Robot* robot) {
  std::random_device rd;
  std::mt19937 gen(rd());

  std::uniform_int_distribution<int> distrib_ability(0, 1);
  int ability_use = distrib_ability(gen);

  while (robot->EnoughEnergyForAbility() && ability_use == 1) {
    std::vector<Coordinates> possible_coords =
        robot->ReturnPossibleAbilityCoords();
    std::vector<Coordinates> coords =
        GetPossibleAbilityCoordinates(possible_coords);
    std::vector<Robot*> targets = GetPossibleAbilityRobots(coords);
    if (coords.size() == 0)
      break;
    std::uniform_int_distribution<int> distrib_teleport(0, coords.size() - 1);
    int teleport = distrib_teleport(gen);
    robot->UseAbility(coords[teleport], coords, targets);
    ability_use = distrib_ability(gen);
  }
}

bool GameModel::GameMove(int x, int y) {
  logger_->ClearMessages();
  if (TryToMove(player_, Coordinates(x, y))) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> distrib_direction(0, 3);
    for (int i = 0; i < robots_.size(); i++) {
      RobotsAbilityUse(robots_[i]);
      int direction = distrib_direction(gen);
      Coordinates shift_coordinates(0, 0);
      switch (direction) {
        case UP:
          shift_coordinates = Coordinates(0, -1);
          break;
        case DOWN:
          shift_coordinates = Coordinates(0, 1);
          break;
        case RIGHT:
          shift_coordinates = Coordinates(1, 0);
          break;
        case LEFT:
          shift_coordinates = Coordinates(-1, 0);
          break;
        default:
          break;
      }
      TryToMove(robots_[i], robots_[i]->GetPosition() + shift_coordinates);
      if (robots_[i]->IsLeveledUp()) {
        robots_[i]->UpgradeAbility();
        robots_[i]->UpdateLevelUp();
      }
    }
    FactoryMove();
    KillRobots();
    IsGameOver();
    if (modifiers_.random_status_each_turn) {
      std::random_device rd;
      std::mt19937 gen(rd());
      std::uniform_int_distribution<int> dist(0, 2);
      StatusType random_type = static_cast<StatusType>(dist(gen));
      StatusFactory status_factory;

      StatusInterface* status = status_factory.CreateStatus(random_type, 1);
      player_->AddNewStatus(status);
      logger_->AddMessage("Вам наложен случайный статус!");
    }
    return true;
  };
  return false;
};

bool GameModel::GameAbilityMove(int x, int y) {
  if (player_->GetCurrentAbilityId() == -1)
    return false;
  Coordinates target_coords = Coordinates(x, y);
  std::vector<Coordinates> players_ability_coords =
      GetPlayersPossibleAbilityCoordinates();
  std::vector<Coordinates> possible_coords =
      GetPossibleAbilityCoordinates(players_ability_coords);
  std::vector<Robot*> robots = GetPossibleAbilityRobots(possible_coords);
  player_->UseAbility(target_coords, possible_coords, robots);

  return true;
}

int GameModel::GetRobotsSize() {
  return robots_.size();
}

int GameModel::GetFieldWidth() {
  return game_field_->GetWidth();
}

int GameModel::GetFieldHeight() {
  return game_field_->GetHeight();
}

std::vector<std::vector<int>> GameModel::GetFieldCellsCrossabilities() {
  return game_field_->GetCellsCrossabilities();
}

std::vector<std::vector<int>> GameModel::GetFieldCellsDifficulties() {
  return game_field_->GetCellsDifficulties();
}

int GameModel::GetPlayersCurrentHealthPoints() {
  return player_->GetCurrentHealthPoints();
};
int GameModel::GetPlayersMaxHealthPoints() {
  return player_->GetMaxHealthPoints();
}

int GameModel::GetPlayersCurrentEnergy() {
  return player_->GetCurrentEnergy();
}

int GameModel::GetPlayersMaxEnergy() {
  return player_->GetMaxEnergy();
}

int GameModel::GetPlayersCurrentExperiencePoints() {
  return player_->GetCurrentExperiencePoints();
}

int GameModel::GetPlayersLevelUpExperiencePoints() {
  return player_->GetLevelUpExperiencePoints();
}

int GameModel::GetPlayersLevel() {
  return player_->GetLevel();
}

int GameModel::GetPlayersAttackPoints() {
  return player_->GetAttackPoints();
}

std::vector<Coordinates> GameModel::GetPlayersPossibleAbilityCoordinates() {
  return player_->ReturnPossibleAbilityCoords();
}

bool GameModel::IsPlayerLeveledUp() {
  return player_->IsLeveledUp();
}

void GameModel::UpdatePlayerLevel() {
  player_->UpdateLevelUp();
}

std::vector<int> GameModel::GetPlayerAbilitiesInfo() {
  return player_->GetAbilitiesInfo();
}

std::vector<int> GameModel::GetPlayerStatusesInfo() {
  return player_->GetStatusesInfo();
}

std::vector<int> GameModel::GetPlayerItemsInfo() {
  return player_->GetInventoryInfo();
}

Coordinates GameModel::GetPlayersPosition() {
  return player_->GetPosition();
}

void GameModel::SetPlayerNewAbility(RobotAbilityType ability_key) {
  player_->SetNewAbility(ability_key);
}

std::vector<Coordinates> GameModel::GetFactoryCoordinates() {
  return factory_->GetAllCoordinates();
};

std::vector<Coordinates> GameModel::GetCoordinatesToHighlight() {
  std::vector<Coordinates> res;
  for (int y = 0; y < game_field_->GetHeight(); y++) {
    for (int x = 0; x < game_field_->GetWidth(); x++) {
      Coordinates target_coordinates = Coordinates(x, y);
      if (game_field_->IsAllowedToMoveToCell(target_coordinates) &&
          CoordinatesInRobotsArea(player_, target_coordinates)) {
        res.push_back(target_coordinates);
      }
    }
  }
  if (using_ability) {
    std::vector<Coordinates> ability_coords =
        GetPossibleAbilityCoordinates(player_->ReturnPossibleAbilityCoords());
    for (int i = 0; i < ability_coords.size(); i++) {
      res.push_back(ability_coords[i]);
    }
  }
  return res;
}

void GameModel::SetCoordinatesVisibility() {
  for (int y = 0; y < game_field_->GetHeight(); y++) {
    for (int x = 0; x < game_field_->GetWidth(); x++) {
      Coordinates target_coordinates = Coordinates(x, y);
      if (IsInFieldOfPlayersView(player_, target_coordinates)) {
        game_field_->FindCellByCoordinates(target_coordinates)
            .SetVisibility(true);
      }
    }
  }
}

void GameModel::ClearCoordinatesVisibility() {
  for (int y = 0; y < game_field_->GetHeight(); y++) {
    for (int x = 0; x < game_field_->GetWidth(); x++) {
      Coordinates target_coordinates = Coordinates(x, y);
      if (game_field_->FindCellByCoordinates(target_coordinates)
              .GetCrossability() != WALL) {
        game_field_->FindCellByCoordinates(target_coordinates)
            .SetVisibility(false);
      }
    }
  }
}

std::vector<Coordinates> GameModel::GetCoordinatesVisibility(bool visibility) {
  std::vector<Coordinates> res;
  for (int y = 0; y < game_field_->GetHeight(); y++) {
    for (int x = 0; x < game_field_->GetWidth(); x++) {
      Coordinates target_coordinates = Coordinates(x, y);
      if (game_field_->FindCellByCoordinates(target_coordinates)
              .GetVisibility() == visibility) {
        res.push_back(target_coordinates);
      }
    }
  }
  return res;
}

std::vector<Coordinates> GameModel::GetCoordinatesWithRobotsWithFriendliness(
    int friendliness) {
  std::vector<Coordinates> res;
  for (int i = 0; i < robots_.size(); i++) {
    if (robots_[i]->GetFriendliness() == friendliness)
      res.push_back(robots_[i]->GetPosition());
  }
  return res;
};

void GameModel::FactoryMove() {
  timer_ += 1;
  if (timer_ == factory_->GetTimer()) {
    timer_ = 0;
    Robot* new_robot = factory_->GenerateRobot();
    if (game_field_->IsAllowedToMoveToCell(new_robot->GetPosition()) &&
        RobotInCell(new_robot->GetPosition()) == NOTHING) {
      robots_.push_back(new_robot);
    } else {
      delete new_robot;
    }
  }
}

void GameModel::SetUsingAbility(bool value) {
  using_ability = value && (player_->GetCurrentAbilityId() != -1);
}

void GameModel::SetPlayersAbilityIdByType(RobotAbilityType type) {
  player_->SetCurrentAbilityIdByType(type);
}

std::vector<Coordinates> GameModel::GetCellsToDisplay(DisplayType type) {
  std::vector<Coordinates> res;
  for (int y = 0; y < game_field_->GetHeight(); y++) {
    for (int x = 0; x < game_field_->GetWidth(); x++) {
      Coordinates cur_coords = Coordinates(x, y);
      if ((type == DisplayType::STANDART) ||
          (type == DisplayType::ROBOTS && RobotInCell(cur_coords) != NOTHING &&
           RobotInCell(cur_coords) != GAMEPLAYER) ||
          (type == DisplayType::WALLS &&
           game_field_->FindCellByCoordinates(cur_coords).GetCrossability() ==
               WALL) ||
          (type == DisplayType::STATUSES &&
           game_field_->FindCellByCoordinates(cur_coords)
                   .GetNumberOfStatuses() != 0)) {
        res.push_back(cur_coords);
      }
    }
  }
  return res;
}

void GameModel::PlayerUseItem(StatusType type) {
  player_->UseItem(type);
}

void GameModel::LoadLevel(Level& level) {
  game_field_ = level.GetField();
  factory_ = level.GetFactory();
  robots_ = level.GetRobots();

  for (int i = 0; i < robots_.size(); i++) {
    if (!game_field_->IsAllowedToMoveToCell(robots_[i]->GetPosition())) {
      throw std::invalid_argument("Invalid robot position.");
    }
  }

  std::vector<Coordinates> factory_coords = factory_->GetAllCoordinates();
  for (int i = 0; i < factory_coords.size(); i++) {
    if (!game_field_->CoordinatesInField(factory_coords[i])) {
      throw std::invalid_argument("Invalid factory position.");
    }
    game_field_->SetCellsCrossability(factory_coords[i], WALL);
  }

  player_->MoveToCoordinates(level.GetPlayerPosition());

  player_->ResetForNewLevel();

  if (modifiers_.keep_statuses_between_levels) {
    player_->ResetEnergyOnly();
  } else {
    player_->ResetForNewLevel();
  }

  game_over_ = false;
  win_ = false;
}

void GameModel::SetPlayer(Player* player) {
  if (player_) {
    delete player_;
  }
  player_ = player;
}

void GameModel::Reset() {
  ClearRobots();

  game_field_ = nullptr;
  factory_ = nullptr;
}

std::vector<int> GameModel::GetPlayerAbilityLevels() {
  return player_->GetAbilityLevels();
}

Robot* GameModel::GetRobotByIndex(int id) {
  if (id < 0 || id >= robots_.size()) {
    return nullptr;
  }
  return robots_[id];
}

void GameModel::ClearRobots() {
  for (auto* r : robots_) {
    if (r) {
      delete r;
    }
  }
  robots_.clear();
}

void GameModel::AddRobot(Robot* robot) {
  if (robot) {
    robots_.push_back(robot);
  }
}

Player* GameModel::GetPlayer() {
  return player_;
}

int GameModel::GetFactoryTimer() {
  return timer_;
}

Coordinates GameModel::GetFactoryLeftUpCoordinates() {
  return factory_->GetLeftUpCoordinates();
}

void GameModel::SetLoadedState(Field* field, Factory* factory, Player* player,
                               std::vector<Robot*> robots, int factory_timer) {
  ClearRobots();
  if (player_)
    delete player_;

  game_field_ = field;
  factory_ = factory;
  player_ = player;
  robots_ = robots;
  timer_ = factory_timer;

  game_over_ = false;
  win_ = false;
}

void GameModel::SetModifiers(DifficultyModifiers modifiers) {
  modifiers_ = modifiers;
}