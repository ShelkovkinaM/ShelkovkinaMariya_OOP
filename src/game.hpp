#ifndef GAME_H
#define GAME_H

#include <vector>

#include "constants.hpp"
#include "game_interface.hpp"
#include "gamemodel.hpp"
#include "logger.hpp"

template <typename LevelGenerator>
class Game : public GameInterface {
   private:
  LevelGenerator* generator_;
  GameModel* model_;
  Logger* logger_;
  Player* player_;
  int current_level_index_;
  GameState state_;
  bool is_level_changed_ = false;

  void LoadCurrentLevel() {
    Level level = generator_->GetLevel(current_level_index_);
    model_->LoadLevel(level);

    is_level_changed_ = true;
  }

  void NextLevel() {
    current_level_index_++;
    int total_levels = generator_->GetLevelsCount();

    if (total_levels != -1 && current_level_index_ >= total_levels) {
      state_ = GameState::WIN;
      return;
    }

    LoadCurrentLevel();
  }

   public:
  Game(LevelGenerator* generator, GameModel* model, Logger* logger,
       Player* player)
      : generator_(generator),
        model_(model),
        logger_(logger),
        player_(player),
        current_level_index_(0),
        state_(GameState::PLAYING) {}

  void StartGame() override {
    if (model_->GetPlayer() != player_) {
      model_->SetPlayer(player_);
    }
    state_ = GameState::PLAYING;
    LoadCurrentLevel();
  }

  void Update() override {
    if (state_ != GameState::PLAYING)
      return;

    if (model_->IsGameOver()) {
      if (model_->GetWin()) {
        NextLevel();
      } else {
        state_ = GameState::LOSE;
      }
    }
  }

  bool IsGameWon() override { return state_ == GameState::WIN; }
  bool IsGameLost() override { return state_ == GameState::LOSE; }
  bool IsPlaying() { return state_ == GameState::PLAYING; }

  bool IsLevelChanged() override { return is_level_changed_; }
  void ResetLevelChanged() override { is_level_changed_ = false; }
  int GetCurrentLevelIndex() override { return current_level_index_; }
  void SetCurrentLevelIndex(int index) override {
    current_level_index_ = index;
    is_level_changed_ = true;
  }
  void StartLoadedGame() override {
    state_ = GameState::PLAYING;
    is_level_changed_ = true;
  }
};

#endif