#ifndef RANDOMLEVELGENERATOR_H
#define RANDOMLEVELGENERATOR_H
#include "level_generator_interface.hpp"

template <int LevelsCount>
class RandomLevelGenerator : public EndlessLevelGenerator {
   public:
  RandomLevelGenerator(AbilityFactory* factory, DifficultyModifiers mods)
      : EndlessLevelGenerator(factory, mods) {}

  int GetLevelsCount() override { return LevelsCount; }
};
#endif