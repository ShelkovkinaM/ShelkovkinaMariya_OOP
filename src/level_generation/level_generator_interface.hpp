#ifndef LEVELGENERATORINTERFACE_H
#define LEVELGENERATORINTERFACE_H
#include "level.hpp"

class LevelGeneratorInterface {
   public:
  virtual ~LevelGeneratorInterface() = default;
  virtual int GetLevelsCount() = 0;
  virtual Level GetLevel(int index) = 0;
};
#endif