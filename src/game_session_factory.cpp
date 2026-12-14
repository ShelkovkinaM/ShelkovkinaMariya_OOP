#include "game_session_factory.hpp"

#include "level_generation/endless_level_generator.hpp"
#include "level_generation/fixed_level_generator.hpp"
#include "level_generation/random_level_generator.hpp"

GameSessionFactory::GameSessionFactory(AbilityFactory* factory, Logger* logger)
    : ability_factory_(factory), logger_(logger) {}

GameSessionFactory::~GameSessionFactory() {
  if (active_generator_)
    delete active_generator_;
}

GameSetup GameSessionFactory::CreateGame(GameMode mode, GameModel* model,
                                         DifficultyModifiers mods) {
  if (active_generator_) {
    delete active_generator_;
    active_generator_ = nullptr;
  }

  Player* player = nullptr;
  GameInterface* session = nullptr;

  switch (mode) {
    case GameMode::FIXED: {
      FixedLevelGenerator* fixed_gen =
          new FixedLevelGenerator(ability_factory_, mods);
      active_generator_ = fixed_gen;
      player = fixed_gen->GetPlayer();
      session =
          new Game<FixedLevelGenerator>(fixed_gen, model, logger_, player);
      break;
    }
    case GameMode::RANDOM: {
      RandomLevelGenerator<3>* random_gen =
          new RandomLevelGenerator<3>(ability_factory_, mods);
      active_generator_ = random_gen;
      player = new Player(10, 1, 5, 1, 0, 0, 3, 3, ability_factory_);
      session =
          new Game<RandomLevelGenerator<3>>(random_gen, model, logger_, player);
      break;
    }
    case GameMode::ENDLESS:
    default: {
      EndlessLevelGenerator* endless_gen =
          new EndlessLevelGenerator(ability_factory_, mods);
      active_generator_ = endless_gen;
      player = new Player(10, 1, 5, 1, 0, 0, 3, 3, ability_factory_);
      session =
          new Game<EndlessLevelGenerator>(endless_gen, model, logger_, player);
      break;
    }
  }

  return {session, player};
}

GameInterface* GameSessionFactory::CreateSessionForLoadedGame(
    GameMode mode, GameModel* model, Player* existing_player) {
  if (active_generator_) {
    delete active_generator_;
    active_generator_ = nullptr;
  }

  switch (mode) {
    case GameMode::ENDLESS:
      active_generator_ =
          new EndlessLevelGenerator(ability_factory_, DifficultyModifiers());
      return new Game<EndlessLevelGenerator>(
          dynamic_cast<EndlessLevelGenerator*>(active_generator_), model,
          logger_, existing_player);

    case GameMode::RANDOM:
      active_generator_ =
          new RandomLevelGenerator<3>(ability_factory_, DifficultyModifiers());
      return new Game<RandomLevelGenerator<3>>(
          dynamic_cast<RandomLevelGenerator<3>*>(active_generator_), model,
          logger_, existing_player);

    case GameMode::FIXED:
    default:
      active_generator_ =
          new FixedLevelGenerator(ability_factory_, DifficultyModifiers());
      return new Game<FixedLevelGenerator>(
          dynamic_cast<FixedLevelGenerator*>(active_generator_), model, logger_,
          existing_player);
  }
}