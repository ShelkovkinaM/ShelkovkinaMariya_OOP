#ifndef GAMELOAD_H
#define GAMELOAD_H

#include <vector>
#include "level.hpp"
#include "nlohmann/json.hpp"
#include "robot_player.hpp"

class GameLoad {
   private:
  Player* player;

   public:
  GameLoad() = default;

  std::vector<Level> LoadFixedLevels(const std::string& filepath,
                                     AbilityFactory* ability_factory);
  Player* GetPlayer();
};
#endif