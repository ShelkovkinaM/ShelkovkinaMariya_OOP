#include "input_handler.hpp"
#include <QKeySequence>
#include <fstream>
#include "nlohmann/json.hpp"

InputHandler::InputHandler() {
  SetDefaultBindings();
}

void InputHandler::SetDefaultBindings() {
  bindings_.clear();
  bindings_[Qt::Key_Up] = GameCommand::MOVE_UP;
  bindings_[Qt::Key_Down] = GameCommand::MOVE_DOWN;
  bindings_[Qt::Key_Left] = GameCommand::MOVE_LEFT;
  bindings_[Qt::Key_Right] = GameCommand::MOVE_RIGHT;

  bindings_[Qt::Key_Q] = GameCommand::USE_ABILITY_1;
  bindings_[Qt::Key_W] = GameCommand::USE_ABILITY_2;
  bindings_[Qt::Key_E] = GameCommand::USE_ABILITY_3;
  bindings_[Qt::Key_R] = GameCommand::USE_ABILITY_4;

  bindings_[Qt::Key_1] = GameCommand::USE_ITEM_1;
  bindings_[Qt::Key_2] = GameCommand::USE_ITEM_2;
  bindings_[Qt::Key_3] = GameCommand::USE_ITEM_3;

  bindings_[Qt::Key_Z] = GameCommand::DISPLAY_STANDART;
  bindings_[Qt::Key_X] = GameCommand::DISPLAY_ROBOTS;
  bindings_[Qt::Key_C] = GameCommand::DISPLAY_WALLS;
  bindings_[Qt::Key_V] = GameCommand::DISPLAY_STATUSES;

  bindings_[Qt::Key_S] = GameCommand::SAVE_GAME;
  bindings_[Qt::Key_L] = GameCommand::LOAD_GAME;
  bindings_[Qt::Key_Escape] = GameCommand::EXIT_TO_MENU;
}

bool InputHandler::LoadConfig(const std::string& filepath) {
  std::ifstream file(filepath);
  if (!file.is_open()) {
    error_message_ =
        "Файл управления не найден. Использовано управление по умолчанию.";
    SetDefaultBindings();
    return false;
  }

  nlohmann::json j;
  try {
    file >> j;
  } catch (...) {
    error_message_ =
        "Ошибка парсинга файла управления. Использовано управление по "
        "умолчанию.";
    SetDefaultBindings();
    return false;
  }

  std::map<GameCommand, int> command_to_key;
  std::map<int, GameCommand> new_bindings;
  bool is_valid = true;
  std::string error_reason;

  std::map<std::string, GameCommand> expected_commands = {
      {"move_up", GameCommand::MOVE_UP},
      {"move_down", GameCommand::MOVE_DOWN},
      {"move_left", GameCommand::MOVE_LEFT},
      {"move_right", GameCommand::MOVE_RIGHT},
      {"use_ability_1", GameCommand::USE_ABILITY_1},
      {"use_ability_2", GameCommand::USE_ABILITY_2},
      {"use_ability_3", GameCommand::USE_ABILITY_3},
      {"use_ability_4", GameCommand::USE_ABILITY_4},
      {"use_item_1", GameCommand::USE_ITEM_1},
      {"use_item_2", GameCommand::USE_ITEM_2},
      {"use_item_3", GameCommand::USE_ITEM_3},
      {"display_standart", GameCommand::DISPLAY_STANDART},
      {"display_robots", GameCommand::DISPLAY_ROBOTS},
      {"display_walls", GameCommand::DISPLAY_WALLS},
      {"display_statuses", GameCommand::DISPLAY_STATUSES},
      {"save_game", GameCommand::SAVE_GAME},
      {"load_game", GameCommand::LOAD_GAME},
      {"exit_to_menu", GameCommand::EXIT_TO_MENU}};

  for (const auto& [cmd_name, cmd_enum] : expected_commands) {
    if (!j.contains(cmd_name)) {
      is_valid = false;
      error_reason =
          "Не на все команды назначена клавиша (отсутствует " + cmd_name + ")";
      break;
    }

    std::string key_str = j[cmd_name].get<std::string>();
    int qt_key = QKeySequence(key_str.c_str())[0];

    if (new_bindings.find(qt_key) != new_bindings.end()) {
      is_valid = false;
      error_reason =
          "Одна клавиша назначена на несколько команд (" + key_str + ")";
      break;
    }

    new_bindings[qt_key] = cmd_enum;
  }

  if (!is_valid) {
    error_message_ = QString::fromStdString(
        error_reason + ". Использовано управление по умолчанию.");
    SetDefaultBindings();
    return false;
  }

  bindings_ = new_bindings;
  error_message_ = "";
  return true;
}

GameCommand InputHandler::GetCommand(int qtKey) const {
  auto it = bindings_.find(qtKey);
  if (it != bindings_.end()) {
    return it->second;
  }
  return GameCommand::UNKNOWN;
}