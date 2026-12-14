#include <QApplication>
#include <fstream>
#include <iostream>
#include <vector>
#include "file_renderer.hpp"
#include "game.hpp"
#include "game_session_factory.hpp"
#include "gamecontroller.hpp"
#include "gui/mainwindow.h"
#include "level_generation/endless_level_generator.hpp"
#include "level_generation/fixed_level_generator.hpp"
#include "level_generation/game_load.hpp"
#include "level_generation/random_level_generator.hpp"
#include "robot_player.hpp"
#include "standard_renderer.hpp"

int main(int argc, char* argv[]) {
  try {
    QApplication app(argc, argv);
    app.setStyle("Fusion");
    MainWindow window;

    AbilityFactory* ability_factory = new AbilityFactory();
    StatusFactory* status_factory = new StatusFactory();
    Logger* game_log = new Logger();

    GameModel* game_model = new GameModel(game_log);

    GameSessionFactory game_session_factory(ability_factory, game_log);
    SaveManager* save_manager = new SaveManager("saved_game.json");

    RendererInterface* default_renderer = new StandardRenderer();

    GameController controller(game_model, &window, &game_session_factory,
                              game_log, save_manager, ability_factory,
                              status_factory, default_renderer);
    window.ShowMenu();
    window.show();
    return app.exec();
  } catch (const std::exception& e) {
    qDebug() << "Error:" << e.what();
    return 1;
  }
}