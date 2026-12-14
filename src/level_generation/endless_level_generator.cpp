#include "endless_level_generator.hpp"
#include <queue>
#include <random>

bool EndlessLevelGenerator::IsLevelConnected(
    std::vector<std::vector<int>>& grid, int start_x, int start_y,
    std::vector<Coordinates>& important_points) {
  int size = grid.size();
  std::vector<std::vector<bool>> visited(size, std::vector<bool>(size, false));
  std::queue<std::pair<int, int>> q;

  if (grid[start_y][start_x] == 0)
    return false;

  q.push({start_x, start_y});
  visited[start_y][start_x] = true;

  int dirs[4][2] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};

  while (!q.empty()) {
    auto [x, y] = q.front();
    q.pop();

    for (int i = 0; i < 4; ++i) {
      int nx = x + dirs[i][0];
      int ny = y + dirs[i][1];

      if (nx >= 0 && nx < size && ny >= 0 && ny < size && grid[ny][nx] == 1 &&
          !visited[ny][nx]) {
        visited[ny][nx] = true;
        q.push({nx, ny});
      }
    }
  }

  for (auto& pt : important_points) {
    if (pt.GetX() < 0 || pt.GetX() >= size || pt.GetY() < 0 ||
        pt.GetY() >= size)
      return false;
    if (!visited[pt.GetY()][pt.GetX()]) {
      return false;
    }
  }
  return true;
}

Level EndlessLevelGenerator::Generate(int level_index) {
  std::mt19937 gen(std::random_device{}());
  int difficulty = level_index + 1;

  int size = std::min(5 + difficulty, 11);

  std::vector<std::vector<int>> crossability(size, std::vector<int>(size, 1));
  std::uniform_int_distribution<int> wall_chance(0, 100);
  int wall_threshold = std::min(5 + difficulty, 15);

  for (int y = 0; y < size; ++y) {
    for (int x = 0; x < size; ++x) {
      if (x == 0 || y == 0 || x == size - 1 || y == size - 1)
        continue;
      if (x == size / 2 || y == size / 2)
        continue;

      if (wall_chance(gen) < wall_threshold) {
        crossability[y][x] = 0;
      }
    }
  }

  int fx = size - 3;
  int fy = size - 3;
  for (int y = fy; y < fy + 2; ++y) {
    for (int x = fx; x < fx + 2; ++x) {
      crossability[y][x] = 0;
    }
  }

  int robot_count = 1 + difficulty;
  std::vector<Coordinates> robot_positions;

  std::vector<Coordinates> safe_spots;
  for (int i = 1; i < size - 3; ++i) {
    safe_spots.push_back({i, size / 2});
    safe_spots.push_back({size / 2, i});
  }

  for (size_t i = 0; i < safe_spots.size(); ++i) {
    std::uniform_int_distribution<int> dist(0, safe_spots.size() - 1);
    int j = dist(gen);

    Coordinates temp = safe_spots[i];
    safe_spots[i] = safe_spots[j];
    safe_spots[j] = temp;
  }

  for (int i = 0; i < robot_count && i < safe_spots.size(); ++i) {
    robot_positions.push_back(safe_spots[i]);
  }

  int factory_period = 20 - (difficulty - 1) * 2;
  if (factory_period < 4) {
    factory_period = 4;
  }

  Level level;
  level.SetField(new Field(size, size, crossability));
  level.SetFactory(new Factory(factory_period, fx, fy, ability_factory_));
  level.SetPlayerPosition(0, 0);

  for (size_t i = 0; i < robot_positions.size(); ++i) {
    int hp = 5 + difficulty * 2;
    int attack = 1 + difficulty;
    int exp = 5 + difficulty * 3;
    bool is_friendly = (i % 4 == 0);
    if (!is_friendly) {
      hp *= modifiers_.enemy_hp_multiplier;
      attack *= modifiers_.enemy_attack_multiplier;
    }

    Robot* robot =
        new Robot(hp, attack, 5, exp, is_friendly, robot_positions[i].GetX(),
                  robot_positions[i].GetY(), 2, ability_factory_);
    level.AddRobot(robot);
  }

  return level;
}

EndlessLevelGenerator::EndlessLevelGenerator(AbilityFactory* factory,
                                             DifficultyModifiers mods)
    : ability_factory_(factory), modifiers_(mods) {}

int EndlessLevelGenerator::GetLevelsCount() {
  return -1;
}

Level EndlessLevelGenerator::GetLevel(int index) {
  return Generate(index);
}
