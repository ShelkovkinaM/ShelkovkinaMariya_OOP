#ifndef ENDLESSLEVELGENERATOR_H
#define ENDLESSLEVELGENERATOR_H

#include <vector>
#include "level_generator_interface.hpp"

class EndlessLevelGenerator : public LevelGeneratorInterface {
   protected:
  AbilityFactory* ability_factory_;
  DifficultyModifiers modifiers_;

  bool IsLevelConnected(std::vector<std::vector<int>>& grid, int start_x,
                        int start_y,
                        std::vector<Coordinates>& important_points);

  Level Generate(int level_index);

   public:
  EndlessLevelGenerator(AbilityFactory* factory, DifficultyModifiers mods);

  int GetLevelsCount() override;

  Level GetLevel(int index) override;
};
#endif