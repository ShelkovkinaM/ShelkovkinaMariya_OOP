#ifndef FIXEDLEVELGENERATOR_H
#define FIXEDLEVELGENERATOR_H
#include "game_load.hpp"
#include "level_generator_interface.hpp"

class FixedLevelGenerator : public LevelGeneratorInterface {
   private:
  std::vector<Level> levels_;
  Player* player_ = nullptr;
  DifficultyModifiers modifiers_;

   public:
  FixedLevelGenerator(AbilityFactory* factory, DifficultyModifiers mods);

  int GetLevelsCount() override;
  Player* GetPlayer();

  Level GetLevel(int index) override;
};
#endif