#ifndef GAMECONTROLLER_H
#define GAMECONTROLLER_H
#include <QObject>
#include <iostream>
#include <vector>
#include "game_interface.hpp"
#include "game_session_factory.hpp"
#include "gamemodel.hpp"
#include "gui/mainwindow.h"
#include "input_handler.hpp"
#include "logger.hpp"
#include "renderer_interface.hpp"
#include "save_manager.hpp"

class MainWindow;

class GameController : public QObject {
  Q_OBJECT

   private:
  GameSessionFactory* session_factory_;
  MainWindow* window_;
  GameModel* model_;
  GameInterface* session_;
  Logger* logger_;
  DisplayType current_display_type_;
  SaveManager* save_manager_;
  AbilityFactory* ability_factory_;
  StatusFactory* status_factory_;
  GameMode current_mode_;
  DifficultyModifiers current_modifiers_;
  bool ability_used_this_turn_ = false;
  RendererInterface* renderer_;
  InputHandler input_handler_;

  void SetTextForRobotsWithFriendliness(int friendliness, const QString& type);
  void SetFactory();

  void UpdateInfo();
  void UpdateUI();
  void Win();
  void Lose();

  void SetAbilityTargetCells();
  void ClearAbilityTargetCells();

  void SetDisplayType();

  void ProcessMove(int target_x, int target_y);

   public:
  GameController(GameModel* model, MainWindow* window,
                 GameSessionFactory* factory, Logger* logger,
                 SaveManager* save_manager, AbilityFactory* ability_factory,
                 StatusFactory* status_factory, RendererInterface* renderer,
                 QObject* parent = nullptr);
  ~GameController();
  void Start();

  void ShowMoveResult();

  void ChangeGameMode(GameMode mode, GameDifficulty difficulty);

  void ApplyDifficulty(GameDifficulty diff);
  void ChangeRenderer(RendererInterface* new_renderer);

   private slots:
  void CellClicked(int y, int x);
  void keyPressed(int key);
  void OnNewGameClicked(GameDifficulty difficulty, bool use_file_render,
                        bool use_file_controls);
  void OnContinueClicked();
};
#endif