#include "save_manager.hpp"
#include <fstream>
#include "nlohmann/json.hpp"
#include "robot.hpp"

SaveManager::SaveManager(const std::string& filepath) : filepath_(filepath) {}

bool SaveManager::HasSaveFile() {
  std::ifstream file(filepath_);
  if (!file.is_open())
    return false;
  file.seekg(0, std::ios::end);
  if (file.tellg() == 0)
    return false;
  return true;
}

bool SaveManager::SaveGame(GameModel* model, int current_level_index,
                           GameMode mode) {

  nlohmann::json j;
  j["current_level"] = current_level_index;
  j["game_mode"] = static_cast<int>(mode);

  j["field"]["width"] = model->GetFieldWidth();
  j["field"]["height"] = model->GetFieldHeight();
  j["field"]["crossability"] = model->GetFieldCellsCrossabilities();

  Coordinates factory_corner = model->GetFactoryLeftUpCoordinates();
  j["factory"]["x"] = factory_corner.GetX();
  j["factory"]["y"] = factory_corner.GetY();
  j["factory"]["timer"] = model->GetFactoryTimer();

  nlohmann::json jp;
  jp["hp"] = model->GetPlayersCurrentHealthPoints();
  jp["max_hp"] = model->GetPlayersMaxHealthPoints();
  jp["attack"] = model->GetPlayersAttackPoints();
  jp["energy"] = model->GetPlayersCurrentEnergy();
  jp["max_energy"] = model->GetPlayersMaxEnergy();
  jp["exp"] = model->GetPlayersCurrentExperiencePoints();
  jp["level"] = model->GetPlayersLevel();
  jp["x"] = model->GetPlayersPosition().GetX();
  jp["y"] = model->GetPlayersPosition().GetY();

  jp["abilities"] = model->GetPlayerAbilityLevels();
  jp["statuses"] = model->GetPlayerStatusesInfo();
  jp["inventory"] = model->GetPlayerItemsInfo();

  j["player"] = jp;

  nlohmann::json jr_array = nlohmann::json::array();
  for (int i = 0; i < model->GetRobotsSize(); ++i) {
    Robot* r = model->GetRobotByIndex(i);
    if (!r)
      continue;

    nlohmann::json jr;
    jr["hp"] = r->GetCurrentHealthPoints();
    jr["max_hp"] = r->GetMaxHealthPoints();
    jr["attack"] = r->GetAttackPoints();
    jr["energy"] = r->GetCurrentEnergy();
    jr["max_energy"] = r->GetMaxEnergy();
    jr["exp"] = r->GetCurrentExperiencePoints();
    jr["level"] = r->GetLevel();
    jr["is_friendly"] = r->GetFriendliness();
    jr["x"] = r->GetPosition().GetX();
    jr["y"] = r->GetPosition().GetY();
    jr["speed"] = r->GetSpeed();

    jr["abilities"] = r->GetAbilityLevels();
    jr["statuses"] = r->GetStatusesInfo();

    jr_array.push_back(jr);
  }
  j["robots"] = jr_array;

  std::ofstream file(filepath_);
  if (!file.is_open())
    return false;
  file << j.dump(4);
  file.close();
  return true;
}

bool SaveManager::LoadGame(GameModel* model, int& out_level_index,
                           GameMode& out_mode, AbilityFactory* ability_factory,
                           StatusFactory* status_factory) {
  std::ifstream file(filepath_);
  if (!file.is_open())
    return false;

  nlohmann::json j;
  try {
    file >> j;
  } catch (...) {
    return false;
  }

  if (!j.contains("player") || !j.contains("current_level") ||
      !j.contains("robots") || !j.contains("game_mode")) {
    return false;
  }

  Player* temp_player = nullptr;
  std::vector<Robot*> temp_robots;

  try {
    int width = j["field"]["width"];
    int height = j["field"]["height"];
    auto crossability =
        j["field"]["crossability"].get<std::vector<std::vector<int>>>();
    Field* new_field = new Field(width, height, crossability);

    int fx = j["factory"]["x"];
    int fy = j["factory"]["y"];
    int ftimer = j["factory"]["timer"];
    Factory* new_factory = new Factory(5, fx, fy, ability_factory);
    auto& jp = j["player"];
    temp_player = new Player(jp["hp"], jp["attack"], jp["energy"], jp["exp"],
                             jp["x"], jp["y"], 3, 3, ability_factory);

    auto player_abilities = jp["abilities"].get<std::vector<int>>();
    for (int i = 0; i < player_abilities.size(); ++i) {
      if (player_abilities[i] > 0) {
        RobotAbilityInterface* ability =
            ability_factory->CreateAbility(static_cast<RobotAbilityType>(i));
        for (int lvl = 1; lvl < player_abilities[i]; ++lvl)
          ability->Upgrade();
        temp_player->AddAbility(ability);
      }
    }

    auto player_statuses = jp["statuses"].get<std::vector<int>>();
    for (int i = 0; i < player_statuses.size(); ++i) {
      if (player_statuses[i] > 0) {
        StatusInterface* status = status_factory->CreateStatus(
            static_cast<StatusType>(i), player_statuses[i]);
        temp_player->AddNewStatus(status);
      }
    }

    auto player_inventory = jp["inventory"].get<std::vector<int>>();
    for (int i = 0; i < player_inventory.size(); ++i) {
      StatusType item_type;
      if (i == 0)
        item_type = StatusType::HEALTH_ITEM;
      else if (i == 1)
        item_type = StatusType::ENERGY_ITEM;
      else
        item_type = StatusType::ATACK_ITEM;

      for (int count = 0; count < player_inventory[i]; ++count) {
        StatusInterface* item = status_factory->CreateStatus(item_type, 5);
        temp_player->AddNewStatus(item);
      }
    }

    for (const auto& jr : j["robots"]) {
      Robot* new_robot = new Robot(jr["hp"], jr["attack"], jr["energy"],
                                   jr["exp"], jr["is_friendly"], jr["x"],
                                   jr["y"], jr["speed"], ability_factory);

      auto r_abilities = jr["abilities"].get<std::vector<int>>();
      for (int i = 0; i < r_abilities.size(); ++i) {
        if (r_abilities[i] > 0) {
          RobotAbilityInterface* ability =
              ability_factory->CreateAbility(static_cast<RobotAbilityType>(i));
          for (int lvl = 1; lvl < r_abilities[i]; ++lvl)
            ability->Upgrade();
          new_robot->AddAbility(ability);
        }
      }

      auto r_statuses = jr["statuses"].get<std::vector<int>>();
      for (int i = 0; i < r_statuses.size(); ++i) {
        if (r_statuses[i] > 0) {
          StatusInterface* status = status_factory->CreateStatus(
              static_cast<StatusType>(i), r_statuses[i]);
          new_robot->AddNewStatus(status);
        }
      }

      temp_robots.push_back(new_robot);
    }

    model->SetLoadedState(new_field, new_factory, temp_player, temp_robots,
                          ftimer);

    out_level_index = j["current_level"];
    out_mode = static_cast<GameMode>(j["game_mode"]);
    return true;

  } catch (const std::exception& e) {
    if (temp_player)
      delete temp_player;
    for (auto* r : temp_robots)
      delete r;
    return false;
  }
}