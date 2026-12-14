#ifndef SAVEMANAGER_H
#define SAVEMANAGER_H
#include <string>
#include "gamemodel.hpp"

class SaveManager {
   private:
  std::string filepath_;

   public:
  SaveManager(const std::string& filepath);
  bool HasSaveFile();

  bool SaveGame(GameModel* model, int current_level_index, GameMode mode);

  bool LoadGame(GameModel* model, int& out_level_index, GameMode& out_mode,
                AbilityFactory* ability_factory, StatusFactory* status_factory);
};
#endif