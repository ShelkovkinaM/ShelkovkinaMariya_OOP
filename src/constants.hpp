#ifndef CONSTANTS_H
#define CONSTANTS_H

#define DOWN 0
#define UP 1
#define RIGHT 2
#define LEFT 3

#define WALL 0
#define ROAD 1
#define SLOW_ROAD 2

#define INVISIBLE 0
#define VISIBLE 1

#define NOTHING -2
#define GAMEPLAYER -1

enum class RobotAbilityType { ROUND_HIT, FAR_HIT, HEAL, TELEPORTATION };

enum class StatusType {
  SLOWDOWN,
  OVERLOAD,
  BURNING,
  SHIELD,
  HEALTH_ITEM,
  ENERGY_ITEM,
  ATACK_ITEM
};

enum class DisplayType { STANDART, ROBOTS, WALLS, STATUSES };

enum class GameState { PLAYING, WIN, LOSE };

enum class GameMode { FIXED, RANDOM, ENDLESS };

enum class GameCommand {
  MOVE_UP,
  MOVE_DOWN,
  MOVE_LEFT,
  MOVE_RIGHT,
  USE_ABILITY_1,
  USE_ABILITY_2,
  USE_ABILITY_3,
  USE_ABILITY_4,
  USE_ITEM_1,
  USE_ITEM_2,
  USE_ITEM_3,
  DISPLAY_STANDART,
  DISPLAY_ROBOTS,
  DISPLAY_WALLS,
  DISPLAY_STATUSES,
  SAVE_GAME,
  LOAD_GAME,
  EXIT_TO_MENU,
  UNKNOWN
};

enum class GameDifficulty { EASY, MEDIUM, HARD };

struct DifficultyModifiers {
  int enemy_hp_multiplier = 1;
  int enemy_attack_multiplier = 1;

  bool one_ability_per_turn = false;
  bool random_status_each_turn = false;
  bool keep_statuses_between_levels = false;
  bool disable_ability_upgrade = false;
};

#endif