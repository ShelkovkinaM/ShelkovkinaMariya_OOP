#ifndef GAMESESSIONFACTORY_H
#define GAMESESSIONFACTORY_H
#include "constants.hpp"
#include "game.hpp"
#include "gamemodel.hpp"
#include "level_generation/level_generator_interface.hpp"

struct GameSetup {
  GameInterface* session;
  Player* player;
};

class GameSessionFactory {
   private:
  AbilityFactory* ability_factory_;
  Logger* logger_;
  LevelGeneratorInterface* active_generator_ = nullptr;

   public:
  GameSessionFactory(AbilityFactory* factory, Logger* logger);
  ~GameSessionFactory();
  GameSetup CreateGame(GameMode mode, GameModel* model,
                       DifficultyModifiers mods);
  GameInterface* CreateSessionForLoadedGame(GameMode mode, GameModel* model,
                                            Player* existing_player);
};
#endif