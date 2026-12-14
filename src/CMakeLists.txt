cmake_minimum_required(VERSION 3.20)
project(oop_game CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_PREFIX_PATH "C:/Qt/6.12.0/mingw_64")

find_package(Qt6 COMPONENTS Widgets REQUIRED)

if(WIN32)
    get_filename_component(
        QT_INSTALL_PREFIX
        "${Qt6_DIR}/../../.."
        ABSOLUTE
    )

    find_program(WINDEPLOYQT_EXECUTABLE
        NAMES windeployqt.exe
        HINTS "${QT_INSTALL_PREFIX}/bin"
        NO_DEFAULT_PATH
    )

    if(NOT WINDEPLOYQT_EXECUTABLE)
        message(FATAL_ERROR
            "Не найден windeployqt.exe в ${QT_INSTALL_PREFIX}/bin"
        )
    endif()
endif()

add_executable(game
    main.cpp
    cell.cpp
    coordinates.cpp
    field.cpp
    gamecontroller.cpp
    gamemodel.cpp
    robot.cpp
    robot_player.cpp
    factory.cpp
    logger.cpp
    gui/mainwindow.cpp 
    gui/mainwindow.h
    gui/mainwindow.ui
    robot_ability/robot_ability.cpp
    robot_ability/robot_far_hit_ability.cpp
    robot_ability/robot_heal_ability.cpp 
    robot_ability/robot_round_hit_ability.cpp
    robot_ability/robot_teleportation_ability.cpp
    robot_ability/robot_ability_factory.cpp
    statuses/burning_status.cpp
    statuses/overload_status.cpp
    statuses/shield_status.cpp
    statuses/slowdown_status.cpp
    statuses/status_factory.cpp
    statuses/item_status.cpp
    statuses/health_item_status.cpp
    statuses/energy_item_status.cpp
    statuses/atack_item_status.cpp
    level_generation/game_load.cpp 
    level_generation/level.cpp
    level_generation/fixed_level_generator.cpp
    level_generation/endless_level_generator.cpp
    game_session_factory.cpp
    save_manager.cpp
    input_handler.cpp
    standard_renderer.cpp
    file_renderer.cpp

)

target_include_directories(game PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/robot_ability
    ${CMAKE_CURRENT_SOURCE_DIR}/statuses
    ${CMAKE_CURRENT_SOURCE_DIR}/gui
)

target_link_libraries(game PRIVATE Qt6::Widgets)

if(WIN32)
    set(PORTABLE_DIR "${CMAKE_BINARY_DIR}/portable_dist")

    add_custom_command(TARGET game POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E make_directory
            "${PORTABLE_DIR}"

        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "$<TARGET_FILE:game>"
            "${PORTABLE_DIR}/$<TARGET_FILE_NAME:game>"

        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${CMAKE_CURRENT_SOURCE_DIR}/controls.json"
            "${CMAKE_CURRENT_SOURCE_DIR}/render_config.json"
            "${CMAKE_CURRENT_SOURCE_DIR}/level_generation/fixed_game_levels.json"
            "${PORTABLE_DIR}"

        COMMAND "${WINDEPLOYQT_EXECUTABLE}"
            --release
            --compiler-runtime
            --dir "${PORTABLE_DIR}"
            "${PORTABLE_DIR}/$<TARGET_FILE_NAME:game>"

        COMMENT "Creating portable version of the game..."
        VERBATIM
    )
endif()