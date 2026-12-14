#include "fixed_level_generator.hpp"

FixedLevelGenerator::FixedLevelGenerator(AbilityFactory* factory,
                                         DifficultyModifiers mods)
    : modifiers_(mods) {
  GameLoad loader;
  levels_ = loader.LoadFixedLevels("fixed_game_levels.json", factory);
  player_ = loader.GetPlayer();

  for (auto& level : levels_) {
    for (auto* robot : level.GetRobots()) {
      if (!robot->GetFriendliness()) {
        int new_hp =
            robot->GetMaxHealthPoints() * modifiers_.enemy_hp_multiplier;
        int new_attack =
            robot->GetAttackPoints() * modifiers_.enemy_attack_multiplier;
        if (new_attack < 1)
          new_attack = 1;
        robot->SetMaxHealthPoints(new_hp);
        robot->SetAttackPoints(new_attack);
      }
    }
  }
}

int FixedLevelGenerator::GetLevelsCount() {
  return levels_.size();
}

Player* FixedLevelGenerator::GetPlayer() {
  return player_;
}

Level FixedLevelGenerator::GetLevel(int index) {
  return levels_[index];
}