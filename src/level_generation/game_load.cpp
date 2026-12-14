#include "game_load.hpp"
#include <fstream>
#include <stdexcept>

std::vector<Level> GameLoad::LoadFixedLevels(const std::string& filepath,
                                             AbilityFactory* ability_factory) {
  std::ifstream file(filepath);
  if (!file.is_open()) {
    throw std::runtime_error("Не удалось открыть файл: " + filepath);
  }
  nlohmann::json j;
  file >> j;

  std::vector<Level> levels;

  const auto& jp = j["player_state"];
  player =
      new Player(jp["health_points"].get<int>(), jp["attack"].get<int>(),
                 jp["energy"].get<int>(), jp["experience_points"].get<int>(),
                 jp["x_value"].get<int>(), jp["y_value"].get<int>(),
                 jp["speed_value"].get<int>(), jp["vision_value"].get<int>(),
                 ability_factory);

  for (const auto& jl : j["levels"]) {
    Level level;

    int width = jl["field"]["width"].get<int>();
    int height = jl["field"]["height"].get<int>();

    std::vector<std::vector<int>> crossability =
        jl["field"]["terrain"].get<std::vector<std::vector<int>>>();

    level.SetField(new Field(width, height, crossability));

    const auto& jf = jl["factory"];
    level.SetFactory(new Factory(jf["spawn_period"].get<int>(),
                                 jf["x"].get<int>(), jf["y"].get<int>(),
                                 ability_factory));

    if (jl.contains("robots")) {
      for (const auto& jr : jl["robots"]) {
        Robot* robot = new Robot(
            jr["health_points"].get<int>(), jr["attack"].get<int>(),
            jr["energy"].get<int>(), jr["experience_points"].get<int>(),
            jr["friendliness_value"].get<bool>(), jr["x_value"].get<int>(),
            jr["y_value"].get<int>(), jr["speed_value"].get<int>(),
            ability_factory);
        level.AddRobot(robot);
      }
    }
    level.SetPlayerPosition(jl["player_spawn"]["x"].get<int>(),
                            jl["player_spawn"]["y"].get<int>());

    levels.push_back(level);
  }

  return levels;
}

Player* GameLoad::GetPlayer() {
  return player;
}