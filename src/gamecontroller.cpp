#include "gamecontroller.hpp"
#include <iostream>
#include <random>
#include "constants.hpp"
#include "renderer_factory.hpp"

GameController::GameController(GameModel* model, MainWindow* window,
                               GameSessionFactory* factory, Logger* logger,
                               SaveManager* save_manager,
                               AbilityFactory* ability_factory,
                               StatusFactory* status_factory,
                               RendererInterface* renderer, QObject* parent)
    : model_{model},
      window_{window},
      session_factory_{factory},
      logger_(logger),
      save_manager_(save_manager),
      ability_factory_(ability_factory),
      status_factory_(status_factory),
      renderer_(renderer),
      session_{nullptr} {
  if (window_) {
    connect(window_, &MainWindow::CellClicked, this,
            &GameController::CellClicked);
    connect(window_, &MainWindow::keyPressed, this,
            &GameController::keyPressed);
    connect(window_, &MainWindow::NewGameClicked, this,
            &GameController::OnNewGameClicked);
    connect(window_, &MainWindow::ContinueGameClicked, this,
            &GameController::OnContinueClicked);
  }
};

GameController::~GameController() {
  delete model_;
  if (renderer_)
    delete renderer_;
}

void GameController::Win() {
  window_->ShowMessage("Congratulations!");
  window_->ShowGameOverDialog("Victory!", "Congratulations!");
  window_->WaitAndClose(300);
};

void GameController::Lose() {
  window_->ShowMessage("Sorry! Maybe next time!");
  window_->ShowGameOverDialog("Defeat...", "Sorry! Maybe next time!");
  window_->WaitAndClose(300);
};

void GameController::Start() {
  session_->StartGame();

  int chosen_player_ability = window_->ShowAbilityDialog();
  model_->SetPlayerNewAbility(
      static_cast<RobotAbilityType>(chosen_player_ability));
  window_->SetCellGrid(model_->GetFieldWidth(), model_->GetFieldHeight(),
                       model_->GetFieldCellsCrossabilities(),
                       model_->GetFieldCellsDifficulties());
  UpdateUI();
  window_->show();
};

void GameController::UpdateInfo() {

  window_->SetLabelHP(model_->GetPlayersCurrentHealthPoints(),
                      model_->GetPlayersMaxHealthPoints());
  window_->SetLabelEnergy(model_->GetPlayersCurrentEnergy(),
                          model_->GetPlayersMaxEnergy());
  window_->SetLabelExperience(model_->GetPlayersCurrentExperiencePoints(),
                              model_->GetPlayersLevelUpExperiencePoints());
  window_->SetLabelLevel(model_->GetPlayersLevel());
  window_->SetLabelAttack(model_->GetPlayersAttackPoints());
  window_->SetAbilitiesLabels(model_->GetPlayerAbilitiesInfo());
  window_->SetStatusesLabels(model_->GetPlayerStatusesInfo());
  window_->SetInventoryLabels(model_->GetPlayerItemsInfo());
}

void GameController::SetTextForRobotsWithFriendliness(int friendliness,
                                                      const QString& type) {
  std::vector<Coordinates> coords =
      model_->GetCoordinatesWithRobotsWithFriendliness(friendliness);
  QString symbol;
  if (type == "enemy") {
    symbol = QString::fromStdString(renderer_->GetEnemySymbol());
  } else {
    symbol = QString::fromStdString(renderer_->GetFriendSymbol());
  }

  for (int i = 0; i < coords.size(); i++) {
    window_->SetCellText(coords[i].GetY(), coords[i].GetX(), symbol, type);
  }
}

void GameController::SetFactory() {
  std::vector<Coordinates> factory_coordinates =
      model_->GetFactoryCoordinates();
  for (int i = 0; i < factory_coordinates.size(); i++) {
    window_->SetFactory(factory_coordinates[i].GetY(),
                        factory_coordinates[i].GetX());
  }
};

void GameController::UpdateUI() {
  for (int y = 0; y < model_->GetFieldHeight(); y++) {
    for (int x = 0; x < model_->GetFieldWidth(); x++) {
      window_->ClearCellText(y, x);
      window_->SetCellHighlight(y, x, "false");
    }
  }
  std::vector<Coordinates> highlights = model_->GetCoordinatesToHighlight();
  for (int i = 0; i < highlights.size(); i++) {
    window_->SetCellHighlight(highlights[i].GetY(), highlights[i].GetX(),
                              "true");
  }
  model_->ClearCoordinatesVisibility();
  model_->SetCoordinatesVisibility();
  SetDisplayType();

  SetFactory();

  for (int visibility = 0; visibility < 2; visibility++) {
    std::vector<Coordinates> view =
        model_->GetCoordinatesVisibility(bool(visibility));
    for (int i = 0; i < view.size(); i++) {
      window_->SetCellVisibility(view[i].GetY(), view[i].GetX(),
                                 bool(visibility));
    }
  }

  SetTextForRobotsWithFriendliness(0, "enemy");
  SetTextForRobotsWithFriendliness(1, "friend");

  Coordinates players_position = model_->GetPlayersPosition();
  QString p_symbol = QString::fromStdString(renderer_->GetPlayerSymbol());
  window_->SetCellText(players_position.GetY(), players_position.GetX(),
                       p_symbol, "player");

  UpdateInfo();
}

void GameController::ShowMoveResult() {
  std::string message;

  while (!logger_->IsEmpty()) {
    message = logger_->GetNextMessage();
    window_->ShowMessage(QString::fromStdString(message));
  }
};

void GameController::ChangeGameMode(GameMode mode, GameDifficulty difficulty) {
  ApplyDifficulty(difficulty);
  model_->SetModifiers(current_modifiers_);
  current_mode_ = mode;
  if (session_) {
    delete session_;
    session_ = nullptr;
  }

  model_->Reset();

  GameSetup setup =
      session_factory_->CreateGame(mode, model_, current_modifiers_);

  session_ = setup.session;

  session_->StartGame();

  window_->ShowGame();

  try {

    window_->SetCellGrid(model_->GetFieldWidth(), model_->GetFieldHeight(),
                         model_->GetFieldCellsCrossabilities(),
                         model_->GetFieldCellsDifficulties());

    UpdateUI();
  } catch (const std::exception& e) {
    window_->ShowMessage("Ошибка отрисовки: " + QString(e.what()));
    return;
  }

  int chosen_player_ability = window_->ShowAbilityDialog();

  model_->SetPlayerNewAbility(
      static_cast<RobotAbilityType>(chosen_player_ability));
  UpdateUI();
}

void GameController::ApplyDifficulty(GameDifficulty diff) {
  current_modifiers_ = DifficultyModifiers();

  if (diff == GameDifficulty::EASY) {
    current_modifiers_.enemy_hp_multiplier = 1;
    current_modifiers_.enemy_attack_multiplier = 1;
  } else if (diff == GameDifficulty::MEDIUM) {
    current_modifiers_.enemy_hp_multiplier = 2;
    current_modifiers_.enemy_attack_multiplier = 2;

    std::vector<int> mods = {0, 1, 2, 3};
    std::random_shuffle(mods.begin(), mods.end());
    switch (mods[0]) {
      case 0:
        current_modifiers_.one_ability_per_turn = true;
        break;
      case 1:
        current_modifiers_.random_status_each_turn = true;
        break;
      case 2:
        current_modifiers_.keep_statuses_between_levels = true;
        break;
      case 3:
        current_modifiers_.disable_ability_upgrade = true;
        break;
    }
  } else if (diff == GameDifficulty::HARD) {
    current_modifiers_.enemy_hp_multiplier = 3;
    current_modifiers_.enemy_attack_multiplier = 3;

    current_modifiers_.one_ability_per_turn = true;
    current_modifiers_.random_status_each_turn = true;
    current_modifiers_.keep_statuses_between_levels = true;
    current_modifiers_.disable_ability_upgrade = true;
  }
}

void GameController::ProcessMove(int target_x, int target_y) {
  if (model_->IsGameOver())
    return;

  if (model_->GetUsingAbility() == true) {
    bool ability = model_->GameAbilityMove(target_x, target_y);
    if (ability) {
      ClearAbilityTargetCells();
      model_->SetUsingAbility(false);
    }
  } else {
    bool moved = model_->GameMove(target_x, target_y);
    if (moved)
      ShowMoveResult();
  }
  ability_used_this_turn_ = false;

  session_->Update();

  if (session_->IsLevelChanged()) {
    window_->SetCellGrid(model_->GetFieldWidth(), model_->GetFieldHeight(),
                         model_->GetFieldCellsCrossabilities(),
                         model_->GetFieldCellsDifficulties());
    session_->ResetLevelChanged();
  }

  UpdateUI();

  if (session_->IsGameLost()) {
    Lose();
    return;
  }

  if (session_->IsGameWon()) {
    Win();
    return;
  }

  if (model_->IsPlayerLeveledUp()) {
    if (!current_modifiers_.disable_ability_upgrade) {
      int chosen_player_ability = window_->ShowAbilityDialog();
      model_->SetPlayerNewAbility(
          static_cast<RobotAbilityType>(chosen_player_ability));
    } else {
      window_->ShowMessage(
          "Повышение уровня! Улучшение способностей заблокировано сложностью.");
    }

    model_->UpdatePlayerLevel();
    UpdateUI();
  }
}

void GameController::CellClicked(int y, int x) {
  ProcessMove(x, y);
}

void GameController::SetAbilityTargetCells() {
  std::vector<Coordinates> possible_coords =
      model_->GetPlayersPossibleAbilityCoordinates();
  for (int i = 0; i < possible_coords.size(); i++) {
    int x = possible_coords[i].GetX();
    int y = possible_coords[i].GetY();
    window_->SetTargetCell(y, x);
    window_->SetCellHighlight(y, x, QString("true"));
  }
}

void GameController::ClearAbilityTargetCells() {
  for (int y = 0; y < model_->GetFieldHeight(); y++) {
    for (int x = 0; x < model_->GetFieldWidth(); x++) {
      window_->ClearTargetCell(y, x);
    }
  }
}

void GameController::SetDisplayType() {
  for (int y = 0; y < model_->GetFieldHeight(); y++) {
    for (int x = 0; x < model_->GetFieldWidth(); x++) {
      window_->SetCellDisplayType(y, x,
                                  static_cast<int>(DisplayType::STANDART));
    }
  }
  std::vector<Coordinates> coords_to_display =
      model_->GetCellsToDisplay(current_display_type_);
  for (int i = 0; i < coords_to_display.size(); i++) {
    window_->SetCellDisplayType(coords_to_display[i].GetY(),
                                coords_to_display[i].GetX(),
                                static_cast<int>(current_display_type_));
  }
}

void GameController::keyPressed(int key) {
  switch (key) {
    case Qt::Key_Up: {
      Coordinates pos = model_->GetPlayersPosition();
      ProcessMove(pos.GetX(), pos.GetY() - 1);
      return;
    }
    case Qt::Key_Down: {
      Coordinates pos = model_->GetPlayersPosition();
      ProcessMove(pos.GetX(), pos.GetY() + 1);
      return;
    }
    case Qt::Key_Left: {
      Coordinates pos = model_->GetPlayersPosition();
      ProcessMove(pos.GetX() - 1, pos.GetY());
      return;
    }
    case Qt::Key_Right: {
      Coordinates pos = model_->GetPlayersPosition();
      ProcessMove(pos.GetX() + 1, pos.GetY());
      return;
    }

    case Qt::Key_S:
      if (save_manager_->SaveGame(model_, session_->GetCurrentLevelIndex(),
                                  current_mode_)) {
        window_->ShowMessage("Игра сохранена!");
      } else {
        window_->ShowMessage("Ошибка сохранения.");
      }
      return;

    case Qt::Key_F9:
      OnContinueClicked();
      return;

    case Qt::Key_Escape:
      window_->ShowMenu();
      return;

    case Qt::Key_1:
      model_->PlayerUseItem(StatusType::HEALTH_ITEM);
      UpdateInfo();
      return;
    case Qt::Key_2:
      model_->PlayerUseItem(StatusType::ENERGY_ITEM);
      UpdateInfo();
      return;
    case Qt::Key_3:
      model_->PlayerUseItem(StatusType::ATACK_ITEM);
      UpdateInfo();
      return;

    case Qt::Key_Q:
      if (current_modifiers_.one_ability_per_turn && ability_used_this_turn_) {
        window_->ShowMessage("В этом ходу вы уже использовали способность!");
        return;
      }
      model_->SetPlayersAbilityIdByType(RobotAbilityType::ROUND_HIT);
      model_->SetUsingAbility(true);
      if (model_->GetUsingAbility())
        SetAbilityTargetCells();
      ability_used_this_turn_ = true;
      UpdateInfo();
      return;
    case Qt::Key_W:
      if (current_modifiers_.one_ability_per_turn && ability_used_this_turn_) {
        window_->ShowMessage("В этом ходу вы уже использовали способность!");
        return;
      }
      model_->SetPlayersAbilityIdByType(RobotAbilityType::FAR_HIT);
      model_->SetUsingAbility(true);
      if (model_->GetUsingAbility())
        SetAbilityTargetCells();
      ability_used_this_turn_ = true;
      UpdateInfo();
      return;
    case Qt::Key_E:
      if (current_modifiers_.one_ability_per_turn && ability_used_this_turn_) {
        window_->ShowMessage("В этом ходу вы уже использовали способность!");
        return;
      }
      model_->SetPlayersAbilityIdByType(RobotAbilityType::HEAL);
      model_->SetUsingAbility(true);
      if (model_->GetUsingAbility())
        SetAbilityTargetCells();
      ability_used_this_turn_ = true;
      UpdateInfo();
      return;
    case Qt::Key_R:
      if (current_modifiers_.one_ability_per_turn && ability_used_this_turn_) {
        window_->ShowMessage("В этом ходу вы уже использовали способность!");
        return;
      }
      model_->SetPlayersAbilityIdByType(RobotAbilityType::TELEPORTATION);
      model_->SetUsingAbility(true);
      if (model_->GetUsingAbility())
        SetAbilityTargetCells();
      ability_used_this_turn_ = true;
      UpdateInfo();
      return;

    case Qt::Key_Z:
      current_display_type_ = DisplayType::STANDART;
      SetDisplayType();
      return;
    case Qt::Key_X:
      current_display_type_ = DisplayType::ROBOTS;
      SetDisplayType();
      return;
    case Qt::Key_C:
      current_display_type_ = DisplayType::WALLS;
      SetDisplayType();
      return;
    case Qt::Key_V:
      current_display_type_ = DisplayType::STATUSES;
      SetDisplayType();
      return;

    default:
      break;
  }
}

void GameController::OnNewGameClicked(GameDifficulty difficulty,
                                      bool use_file_render,
                                      bool use_file_controls) {
  if (renderer_) {
    delete renderer_;
    renderer_ = nullptr;
  }
  RendererFactory renderer_factory;
  renderer_ = renderer_factory.CreateRenderer(use_file_render);

  window_->SetRenderer(renderer_);

  if (use_file_controls) {
    input_handler_.LoadConfig("controls.json");
  } else {
    input_handler_.SetDefaultBindings();
  }
  QStringList items;
  items << "Бесконечный" << "Случайный" << "Фиксированный";
  bool ok;
  QString choice = QInputDialog::getItem(window_, "Режим", "Выберите:", items,
                                         0, false, &ok);
  if (!ok)
    return;

  GameMode mode = GameMode::FIXED;
  if (choice == "Случайный")
    mode = GameMode::RANDOM;
  else if (choice == "Бесконечный")
    mode = GameMode::ENDLESS;

  ChangeGameMode(mode, difficulty);
}

void GameController::OnContinueClicked() {

  if (!save_manager_->HasSaveFile()) {
    window_->ShowMessage("Сохранений нет.");
    return;
  }

  int level = 0;
  GameMode mode = GameMode::FIXED;

  if (!save_manager_->LoadGame(model_, level, mode, ability_factory_,
                               status_factory_)) {
    window_->ShowMessage("Ошибка загрузки: данные повреждены.");
    return;
  }

  if (session_) {
    delete session_;
    session_ = nullptr;
  }

  current_mode_ = mode;
  session_ = session_factory_->CreateSessionForLoadedGame(mode, model_,
                                                          model_->GetPlayer());

  if (!session_) {
    return;
  }

  session_->SetCurrentLevelIndex(level);

  session_->StartLoadedGame();

  window_->ShowGame();

  window_->SetCellGrid(model_->GetFieldWidth(), model_->GetFieldHeight(),
                       model_->GetFieldCellsCrossabilities(),
                       model_->GetFieldCellsDifficulties());

  UpdateUI();

  window_->ShowMessage("Игра загружена!");
}

void GameController::ChangeRenderer(RendererInterface* new_renderer) {
  renderer_ = new_renderer;
  window_->SetRenderer(renderer_);
  UpdateUI();
}