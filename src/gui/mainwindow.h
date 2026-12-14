#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QComboBox>
#include <QGridLayout>
#include <QInputDialog>
#include <QKeyEvent>
#include <QLabel>
#include <QMainWindow>
#include <QPushButton>
#include <QStackedWidget>
#include "constants.hpp"
#include "renderer_interface.hpp"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
};
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
  Q_OBJECT
   public:
  explicit MainWindow(QWidget* parent = nullptr);
  ~MainWindow();

  void SetCellGrid(int width, int height, std::vector<std::vector<int>> styles,
                   std::vector<std::vector<int>> difficulties);

  void SetCellText(int y, int x, const QString& text, const QString& style);
  void ClearCellText(int y, int x);

  void SetCellHighlight(int y, int x, const QString& highlight);
  void SetFactory(int y, int x);
  void SetCellVisibility(int y, int x, bool visible);
  void SetTargetCell(int y, int x);
  void ClearTargetCell(int y, int x);

  void SetCellDisplayType(int y, int x, int type);

  void ShowMessage(const QString& text, int timeoutMs = 2000);
  void WaitAndClose(int delayMs = 2000);

  void SetLabelHP(int current, int max);
  void SetLabelEnergy(int current, int max);
  void SetLabelExperience(int current, int max);
  void SetLabelLevel(int level);
  void SetLabelAttack(int attack);

  void SetAbilitiesLabels(std::vector<int> levels);
  void SetStatusesLabels(std::vector<int> levels);
  void SetInventoryLabels(std::vector<int> levels);

  int ShowAbilityDialog();
  void ShowGameOverDialog(const QString& title, const QString& text);

  void ShowMenu();
  void ShowGame();
  void SetContinueButtonEnabled(bool enabled);

  void SetRenderer(RendererInterface* renderer);
  void UpdateStyleSheet();

   signals:
  void CellClicked(int y, int x);
  void keyPressed(int key);
  void ContinueGameClicked(bool use_file_render, bool use_file_controls);
  void NewGameClicked(GameDifficulty difficulty, bool use_file_render,
                      bool use_file_controls);

   private slots:
  void OnCellClicked();
  void keyPressEvent(QKeyEvent* event);

   private:
  Ui::MainWindow* ui;
  QGridLayout* cell_grid;
  QVBoxLayout* main_layout;
  QHBoxLayout* ability_layout;
  QHBoxLayout* info_layout;
  QHBoxLayout* statuses_layout;
  QHBoxLayout* inventory_layout;
  QLabel* hp_label;
  QLabel* energy_label;
  QLabel* experience_label;
  QLabel* level_label;
  QLabel* attack_label;

  QLabel* round_hit_label;
  QLabel* far_hit_label;
  QLabel* heal_label;
  QLabel* teleportation_label;

  QLabel* slowdown_label;
  QLabel* overload_label;
  QLabel* burning_label;
  QLabel* shield_label;

  QLabel* health_item_label;
  QLabel* energy_item_label;
  QLabel* atack_item_label;

  QStackedWidget* stacked_widget_;
  QWidget* menu_page_;
  QWidget* game_page_;
  QPushButton* btn_new_game_;
  QPushButton* btn_continue_;
  QComboBox* render_combo_;
  QComboBox* input_combo_;

  RendererInterface* renderer_;

  void CleanCellGrid();
};

#endif