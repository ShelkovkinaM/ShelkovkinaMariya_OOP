#include "mainwindow.h"
#include <QMessageBox>
#include <QStatusBar>
#include <QStyle>
#include <QTimer>
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent), ui(new Ui::MainWindow) {

  ui->setupUi(this);

  ui->centralwidget->setStyleSheet(
      "QPushButton[fonttype=\"player\"] {"
      "   color: #1A5FB4;"
      "   font-weight: bold;"
      "}"
      "QPushButton[visibility=\"true\"][fonttype=\"enemy\"] {"
      "   color: #B00020;"
      "   font-weight: bold;"
      "}"
      "QPushButton[visibility=\"true\"][fonttype=\"friend\"] {"
      "   color: #1A7A1A;"
      "   font-weight: bold;"
      "}"

      "QPushButton[visibility=\"false\"][celltype=\"wall\"] {"
      "   background-color: #000000;"
      "   border: 2px solid #000000;"
      "}"

      "QPushButton[visibility=\"true\"][celltype=\"wall\"] {"
      "   background-color: #4A4A4A;"
      "   border: 2px solid #2B2B2B;"
      "}"
      "QPushButton[display=\"walls\"][visibility=\"true\"][celltype=\"wall\"] {"
      "   border: 2px solid #00BFFF;"
      "}"
      "QPushButton[visibility=\"false\"][celltype=\"road\"] {"
      "   background-color: #000000;"
      "   border: 2px solid #000000;"
      "}"

      "QPushButton[visibility=\"true\"][celltype=\"road\"][difficulty=\"1\"] {"
      "   background-color: #9BC48F;"
      "   border: 2px solid #6B9E64;"
      "}"
      "QPushButton[visibility=\"true\"][highlight=\"true\"][celltype=\"road\"]["
      "difficulty=\"1\"]:"
      "hover {"
      "   background-color: #82B375;"
      "   border: 2px solid #4F7A49;"
      "}"

      "QPushButton[visibility=\"true\"][celltype=\"road\"][difficulty=\"2\"] {"
      "   background-color: #6FA862;"
      "   border: 2px solid #4A7A40;"
      "}"
      "QPushButton[visibility=\"true\"][highlight=\"true\"][celltype=\"road\"]["
      "difficulty=\"2\"]:"
      "hover {"
      "   background-color: #5C9450;"
      "   border: 2px solid #345C2C;"
      "}"

      "QPushButton[display=\"statuses\"][visibility=\"true\"][celltype="
      "\"road\"] {"
      "   border: 2px solid #00BFFF;"
      "}"

      "QPushButton[display=\"robots\"][visibility=\"true\"][celltype="
      "\"road\"] {"
      "   border: 2px solid #00BFFF;"
      "}"
      "QPushButton[visibility=\"false\"][celltype=\"factory\"] {"
      "   background-color: #000000;"
      "   border: 2px solid #000000;"
      "}"
      "QPushButton[visibility=\"true\"][celltype=\"factory\"] {"
      "   background-color: #b10bcb;"
      "   border: 2px solid #200151;"
      "}"
      "QPushButton[target=\"true\"][visibility=\"true\"][celltype=\"road\"] {"
      "   border: 2px solid #1A5FB4;"
      "}"
      "QPushButton[target=\"true\"][visibility=\"false\"][celltype=\"road\"] {"
      "   border: 2px solid #1A5FB4;"
      "}"
      "QPushButton[display=\"robots\"][target=\"true\"][visibility=\"true\"]["
      "celltype=\"road\"] {"
      "   border: 2px solid #1A5FB4;"
      "}"
      "QPushButton[display=\"statuses\"][target=\"true\"][visibility=\"true\"]["
      "celltype=\"road\"] {"
      "   border: 2px solid #1A5FB4;"
      "}"
      "QPushButton[target=\"true\"][visibility=\"false\"][celltype=\"road\"] :"
      "hover{"
      "   background-color: #1e1e1e;"
      "   border: 2px solid #4A8FDC;"
      "}"
      "QPushButton[target=\"true\"][visibility=\"true\"][highlight=\"true\"]["
      "celltype=\"road\"]["
      "difficulty=\"1\"]:"
      "hover {"
      "   background-color: #82B375;"
      "   border: 2px solid #4A8FDC;"
      "}"
      "QPushButton[target=\"true\"][visibility=\"true\"][highlight=\"true\"]["
      "celltype=\"road\"]["
      "difficulty=\"2\"]:"
      "hover {"
      "   background-color: #5C9450;"
      "   border: 2px solid #4A8FDC;"
      "}");

  stacked_widget_ = new QStackedWidget(ui->centralwidget);

  QVBoxLayout* central_layout = new QVBoxLayout(ui->centralwidget);
  central_layout->setContentsMargins(0, 0, 0, 0);
  central_layout->addWidget(stacked_widget_);

  menu_page_ = new QWidget();
  QVBoxLayout* menu_layout = new QVBoxLayout(menu_page_);
  menu_layout->setAlignment(Qt::AlignCenter);

  QLabel* title_label = new QLabel("Меню игры", this);
  QFont title_font;
  title_font.setPointSize(24);
  title_font.setBold(true);
  title_label->setFont(title_font);
  title_label->setAlignment(Qt::AlignCenter);
  QLabel* diff_label = new QLabel("Сложность:", this);

  QComboBox* diff_combo = new QComboBox(this);
  diff_combo->addItem("Легко", static_cast<int>(GameDifficulty::EASY));
  diff_combo->addItem("Средне", static_cast<int>(GameDifficulty::MEDIUM));
  diff_combo->addItem("Сложно", static_cast<int>(GameDifficulty::HARD));

  menu_layout->addWidget(diff_label);
  menu_layout->addWidget(diff_combo);

  btn_new_game_ = new QPushButton("Начать новую игру", this);
  btn_continue_ = new QPushButton("Продолжить игру", this);

  QFont btn_font;
  btn_font.setPointSize(14);
  btn_new_game_->setFont(btn_font);
  btn_continue_->setFont(btn_font);

  menu_layout->addWidget(title_label);
  menu_layout->addSpacing(30);
  menu_layout->addWidget(btn_new_game_);
  menu_layout->addWidget(btn_continue_);
  menu_layout->addStretch();

  QLabel* render_label = new QLabel("Визуализация:", this);
  render_combo_ = new QComboBox(this);
  render_combo_->addItem("Стандартная", false);
  render_combo_->addItem("Из файла (render_config.json)", true);

  QLabel* input_label = new QLabel("Управление:", this);
  input_combo_ = new QComboBox(this);
  input_combo_->addItem("По умолчанию", false);
  input_combo_->addItem("Из файла (controls.json)", true);

  menu_layout->addWidget(render_label);
  menu_layout->addWidget(render_combo_);
  menu_layout->addWidget(input_label);
  menu_layout->addWidget(input_combo_);
  menu_layout->addSpacing(20);

  connect(btn_new_game_, &QPushButton::clicked, this, [=]() {
    int diff = diff_combo->currentData().toInt();
    bool use_render = render_combo_->currentData().toBool();
    bool use_controls = input_combo_->currentData().toBool();
    emit NewGameClicked(static_cast<GameDifficulty>(diff), use_render,
                        use_controls);
  });

  connect(btn_continue_, &QPushButton::clicked, this, [=]() {
    bool use_render = render_combo_->currentData().toBool();
    bool use_controls = input_combo_->currentData().toBool();
    emit ContinueGameClicked(use_render, use_controls);
  });

  game_page_ = new QWidget();
  main_layout = new QVBoxLayout(game_page_);
  main_layout->setSpacing(4);

  ability_layout = new QHBoxLayout();
  ability_layout->setSpacing(12);
  ability_layout->setContentsMargins(8, 4, 8, 4);

  round_hit_label = new QLabel("", this);
  far_hit_label = new QLabel("", this);
  heal_label = new QLabel("", this);
  teleportation_label = new QLabel("", this);

  QFont infoFont;
  infoFont.setPointSize(11);
  infoFont.setBold(true);

  round_hit_label->setFont(infoFont);
  far_hit_label->setFont(infoFont);
  heal_label->setFont(infoFont);
  teleportation_label->setFont(infoFont);

  ability_layout->addWidget(round_hit_label, 1);
  ability_layout->addWidget(far_hit_label, 1);
  ability_layout->addWidget(heal_label, 1);
  ability_layout->addWidget(teleportation_label, 1);
  ability_layout->addStretch(1);

  statuses_layout = new QHBoxLayout();
  statuses_layout->setSpacing(12);
  statuses_layout->setContentsMargins(8, 4, 8, 4);

  slowdown_label = new QLabel("", this);
  overload_label = new QLabel("", this);
  burning_label = new QLabel("", this);
  shield_label = new QLabel("", this);

  slowdown_label->setFont(infoFont);
  overload_label->setFont(infoFont);
  burning_label->setFont(infoFont);
  shield_label->setFont(infoFont);

  statuses_layout->addWidget(slowdown_label, 1);
  statuses_layout->addWidget(overload_label, 1);
  statuses_layout->addWidget(burning_label, 1);
  statuses_layout->addWidget(shield_label, 1);
  statuses_layout->addStretch(1);

  inventory_layout = new QHBoxLayout();
  inventory_layout->setSpacing(12);
  inventory_layout->setContentsMargins(8, 4, 8, 4);

  health_item_label = new QLabel("", this);
  energy_item_label = new QLabel("", this);
  atack_item_label = new QLabel("", this);

  health_item_label->setFont(infoFont);
  energy_item_label->setFont(infoFont);
  atack_item_label->setFont(infoFont);

  inventory_layout->addWidget(health_item_label, 1);
  inventory_layout->addWidget(energy_item_label, 1);
  inventory_layout->addWidget(atack_item_label, 1);
  inventory_layout->addStretch(1);

  info_layout = new QHBoxLayout();
  info_layout->setSpacing(12);
  info_layout->setContentsMargins(8, 4, 8, 4);

  hp_label = new QLabel("", this);
  energy_label = new QLabel("", this);
  experience_label = new QLabel("", this);
  level_label = new QLabel("", this);
  attack_label = new QLabel("", this);

  hp_label->setFont(infoFont);
  energy_label->setFont(infoFont);
  experience_label->setFont(infoFont);
  level_label->setFont(infoFont);
  attack_label->setFont(infoFont);

  info_layout->addWidget(hp_label, 1);
  info_layout->addWidget(energy_label, 1);
  info_layout->addWidget(experience_label, 1);
  info_layout->addWidget(level_label, 1);
  info_layout->addWidget(attack_label, 1);
  info_layout->addStretch(1);

  main_layout->addLayout(ability_layout, 0);
  main_layout->addLayout(info_layout, 0);
  main_layout->addLayout(statuses_layout, 0);
  main_layout->addLayout(inventory_layout, 0);

  QWidget* grid_widget = new QWidget(this);
  cell_grid = new QGridLayout(grid_widget);
  cell_grid->setSpacing(0);
  cell_grid->setContentsMargins(0, 0, 0, 0);
  main_layout->addWidget(grid_widget, 1);

  stacked_widget_->addWidget(menu_page_);
  stacked_widget_->addWidget(game_page_);

  stacked_widget_->setCurrentWidget(menu_page_);
}

MainWindow::~MainWindow() {
  delete ui;
}

void MainWindow::ShowMenu() {
  stacked_widget_->setCurrentWidget(menu_page_);
}

void MainWindow::ShowGame() {
  stacked_widget_->setCurrentWidget(game_page_);
}

void MainWindow::SetContinueButtonEnabled(bool enabled) {
  btn_continue_->setEnabled(enabled);
}

void MainWindow::SetCellGrid(int width, int height,
                             std::vector<std::vector<int>> styles,
                             std::vector<std::vector<int>> difficulties) {
  if (!(styles.size() == height && styles[0].size() == width)) {
    throw std::invalid_argument("Invalid styles length.");
  }

  CleanCellGrid();
  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      QPushButton* button = new QPushButton(QString(""), ui->centralwidget);

      button->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
      button->QObject::setProperty("row", y);
      button->QObject::setProperty("column", x);
      button->setObjectName(QString("btn_%1_%2").arg(y).arg(x));
      QFont font = button->font();
      font.setPointSize(button->width() * 0.5);
      font.setBold(true);
      button->setProperty("visibility", "false");
      button->setFont(font);
      if (styles[y][x] == 1) {
        button->setProperty("celltype", "road");
        button->setProperty("difficulty",
                            QString("%1").arg(difficulties[y][x]));
      } else {
        button->setProperty("celltype", "wall");
        button->setEnabled(true);
      }
      connect(button, &QPushButton::clicked, this, &MainWindow::OnCellClicked);

      cell_grid->addWidget(button, y, x);
    }
  }
}

void MainWindow::CleanCellGrid() {
  QLayoutItem* item;
  while ((item = cell_grid->takeAt(0)) != nullptr) {
    delete item->widget();
    delete item;
  }
}

void MainWindow::SetCellText(int y, int x, const QString& text,
                             const QString& style) {
  QString name = QString("btn_%1_%2").arg(y).arg(x);
  QPushButton* button = ui->centralwidget->findChild<QPushButton*>(name);
  if (!button)
    return;
  button->setProperty("fonttype", style);
  button->style()->unpolish(button);
  button->style()->polish(button);
  button->setText(text);
}

void MainWindow::ClearCellText(int y, int x) {
  QString name = QString("btn_%1_%2").arg(y).arg(x);
  QPushButton* button = ui->centralwidget->findChild<QPushButton*>(name);
  if (!button)
    return;
  button->setText("");
  button->setProperty("fonttype", "");
  button->style()->unpolish(button);
  button->style()->polish(button);
}

void MainWindow::SetCellHighlight(int y, int x, const QString& highlight) {
  QString name = QString("btn_%1_%2").arg(y).arg(x);
  QPushButton* button = ui->centralwidget->findChild<QPushButton*>(name);
  if (!button)
    return;
  button->setProperty("highlight", highlight);
  button->style()->unpolish(button);
  button->style()->polish(button);
}

void MainWindow::SetFactory(int y, int x) {
  QString name = QString("btn_%1_%2").arg(y).arg(x);
  QPushButton* button = ui->centralwidget->findChild<QPushButton*>(name);
  if (!button)
    return;
  button->setProperty("celltype", "factory");
  button->style()->unpolish(button);
  button->style()->polish(button);
}

void MainWindow::SetCellVisibility(int y, int x, bool visible) {
  QString name = QString("btn_%1_%2").arg(y).arg(x);
  QPushButton* button = ui->centralwidget->findChild<QPushButton*>(name);
  if (!button)
    return;

  button->setProperty("visibility", visible ? "true" : "false");
  button->style()->unpolish(button);
  button->style()->polish(button);
}

void MainWindow::SetTargetCell(int y, int x) {
  QString name = QString("btn_%1_%2").arg(y).arg(x);
  QPushButton* button = ui->centralwidget->findChild<QPushButton*>(name);
  if (!button)
    return;

  button->setProperty("target", "true");
  button->style()->unpolish(button);
  button->style()->polish(button);
}

void MainWindow::ClearTargetCell(int y, int x) {
  QString name = QString("btn_%1_%2").arg(y).arg(x);
  QPushButton* button = ui->centralwidget->findChild<QPushButton*>(name);
  if (!button)
    return;

  button->setProperty("target", "false");
  button->style()->unpolish(button);
  button->style()->polish(button);
}

void MainWindow::SetCellDisplayType(int y, int x, int type) {
  QString name = QString("btn_%1_%2").arg(y).arg(x);
  QPushButton* button = ui->centralwidget->findChild<QPushButton*>(name);
  if (!button)
    return;
  QString display_type;
  switch (type) {
    case 0:
      display_type = "standart";
      break;
    case 1:
      display_type = "robots";
      break;
    case 2:
      display_type = "walls";
      break;
    case 3:
      display_type = "statuses";
      break;
    default:
      break;
  }
  button->setProperty("display", display_type);
  button->style()->unpolish(button);
  button->style()->polish(button);
}

void MainWindow::OnCellClicked() {
  QPushButton* button = qobject_cast<QPushButton*>(sender());
  if (!button)
    return;
  emit CellClicked(button->property("row").toInt(),
                   button->property("column").toInt());
}

void MainWindow::keyPressEvent(QKeyEvent* event) {
  emit keyPressed(event->key());
}

void MainWindow::ShowMessage(const QString& text, int timeoutMs) {
  statusBar()->showMessage(text, timeoutMs);
};

void MainWindow::WaitAndClose(int delayMs) {

  QTimer::singleShot(delayMs, qApp, []() { QApplication::quit(); });
};

void MainWindow::SetLabelHP(int current, int max) {
  hp_label->setText(QString("HP: %1 / %2").arg(current).arg(max));
};

void MainWindow::SetLabelEnergy(int current, int max) {
  energy_label->setText(QString("Energy: %1 / %2").arg(current).arg(max));
};

void MainWindow::SetLabelExperience(int current, int max) {
  experience_label->setText(QString("EXP: %1 / %2").arg(current).arg(max));
};

void MainWindow::SetLabelLevel(int level) {
  level_label->setText(QString("Level: %1").arg(level));
};

void MainWindow::SetLabelAttack(int attack) {
  attack_label->setText(QString("Atk: %1").arg(attack));
};

void MainWindow::SetAbilitiesLabels(std::vector<int> levels) {
  std::vector<QLabel*> labels = {round_hit_label, far_hit_label, heal_label,
                                 teleportation_label};
  round_hit_label->setText(QString("Q: round heat"));
  far_hit_label->setText(QString("W: far heat"));
  heal_label->setText(QString("E: heal"));
  teleportation_label->setText(QString("R: teleportation"));
  for (int i = 0; i < 4; i++) {
    if (levels[i] == 0) {
      labels[i]->setStyleSheet("color: grey;");
    } else {
      labels[i]->setStyleSheet("color: black;");
    }
  }
};

void MainWindow::SetStatusesLabels(std::vector<int> levels) {
  std::vector<QLabel*> labels = {slowdown_label, overload_label, burning_label,
                                 shield_label};
  slowdown_label->setText(QString("SLOWDOWN (%1)").arg(levels[0]));
  overload_label->setText(QString("OVERLOAD (%1)").arg(levels[1]));
  burning_label->setText(QString("BURNING (%1)").arg(levels[2]));
  shield_label->setText(QString("SHIELD (%1)").arg(levels[3]));
  for (int i = 0; i < 4; i++) {
    if (levels[i] == 0) {
      labels[i]->setStyleSheet("color: grey;");
    } else {
      labels[i]->setStyleSheet("color: black;");
    }
  }
};

void MainWindow::SetInventoryLabels(std::vector<int> levels) {
  std::vector<QLabel*> labels = {health_item_label, energy_item_label,
                                 atack_item_label};
  health_item_label->setText(QString("1: Health items (%1)").arg(levels[0]));
  energy_item_label->setText(QString("2: Energy items (%1)").arg(levels[1]));
  atack_item_label->setText(QString("3: Atack items (%1)").arg(levels[2]));
  for (int i = 0; i < 3; i++) {
    if (levels[i] == 0) {
      labels[i]->setStyleSheet("color: grey;");
    } else {
      labels[i]->setStyleSheet("color: black;");
    }
  }
}

int MainWindow::ShowAbilityDialog() {
  bool ok;
  QStringList items;
  items << "Круговой удар" << "Дальний удар" << "Лечение" << "Телепортация";

  QString item = QInputDialog::getItem(this, "Выбор способности",
                                       "Способность:", items, 0, false, &ok);
  return items.indexOf(item);
}

void MainWindow::ShowGameOverDialog(const QString& title, const QString& text) {
  QMessageBox box(this);
  box.setWindowTitle(title);
  box.setText(text);
  box.setIcon(QMessageBox::Information);
  box.setStandardButtons(QMessageBox::Ok);
  box.exec();
}

void MainWindow::SetRenderer(RendererInterface* renderer) {
  renderer_ = renderer;
  UpdateStyleSheet();
}

void MainWindow::UpdateStyleSheet() {
  if (!renderer_)
    return;

  std::string player_css = renderer_->GetPlayerCss();
  std::string enemy_css = renderer_->GetEnemyCss();
  std::string friend_css = renderer_->GetFriendCss();
  std::string wall_css = renderer_->GetWallCss();
  std::string factory_css = renderer_->GetFactoryCss();
  std::string road1_css = renderer_->GetRoadCss(1);
  std::string road2_css = renderer_->GetRoadCss(2);

  QString qss =
      QString(
          "QPushButton[fonttype=\"player\"] { %1 font-weight: bold; }"
          "QPushButton[visibility=\"true\"][fonttype=\"enemy\"] { %2 "
          "font-weight: bold; }"
          "QPushButton[visibility=\"true\"][fonttype=\"friend\"] { %3 "
          "font-weight: bold; }"

          "QPushButton[visibility=\"false\"][celltype=\"wall\"] {"
          "   background-color: #000000;"
          "   border: 2px solid #000000;"
          "}"

          "QPushButton[visibility=\"true\"][celltype=\"wall\"] { %4 }"
          "QPushButton[display=\"walls\"][visibility=\"true\"][celltype="
          "\"wall\"] {"
          "   border: 2px solid #00BFFF;"
          "}"
          "QPushButton[visibility=\"false\"][celltype=\"road\"] {"
          "   background-color: #000000;"
          "   border: 2px solid #000000;"
          "}"

          "QPushButton[visibility=\"true\"][celltype=\"road\"][difficulty="
          "\"1\"] { %5 }"
          "QPushButton[visibility=\"true\"][highlight=\"true\"][celltype="
          "\"road\"][difficulty=\"1\"]:hover {"
          "   background-color: #82B375;"
          "   border: 2px solid #4F7A49;"
          "}"

          "QPushButton[visibility=\"true\"][celltype=\"road\"][difficulty="
          "\"2\"] { %6 }"
          "QPushButton[visibility=\"true\"][highlight=\"true\"][celltype="
          "\"road\"][difficulty=\"2\"]:hover {"
          "   background-color: #5C9450;"
          "   border: 2px solid #345C2C;"
          "}"

          "QPushButton[display=\"statuses\"][visibility=\"true\"][celltype="
          "\"road\"] {"
          "   border: 2px solid #00BFFF;"
          "}"
          "QPushButton[display=\"robots\"][visibility=\"true\"][celltype="
          "\"road\"] {"
          "   border: 2px solid #00BFFF;"
          "}"

          "QPushButton[visibility=\"false\"][celltype=\"factory\"] {"
          "   background-color: #000000;"
          "   border: 2px solid #000000;"
          "}"
          "QPushButton[visibility=\"true\"][celltype=\"factory\"] { %7 }"

          "QPushButton[target=\"true\"][visibility=\"true\"][celltype=\"road\"]"
          " {"
          "   border: 2px solid #1A5FB4;"
          "}"
          "QPushButton[target=\"true\"][visibility=\"false\"][celltype="
          "\"road\"] {"
          "   border: 2px solid #1A5FB4;"
          "}"
          "QPushButton[display=\"robots\"][target=\"true\"][visibility="
          "\"true\"][celltype=\"road\"] {"
          "   border: 2px solid #1A5FB4;"
          "}"
          "QPushButton[display=\"statuses\"][target=\"true\"][visibility="
          "\"true\"][celltype=\"road\"] {"
          "   border: 2px solid #1A5FB4;"
          "}"
          "QPushButton[target=\"true\"][visibility=\"false\"][celltype="
          "\"road\"] :hover {"
          "   background-color: #1e1e1e;"
          "   border: 2px solid #4A8FDC;"
          "}"
          "QPushButton[target=\"true\"][visibility=\"true\"][highlight="
          "\"true\"][celltype=\"road\"][difficulty=\"1\"]:hover {"
          "   background-color: #82B375;"
          "   border: 2px solid #4A8FDC;"
          "}"
          "QPushButton[target=\"true\"][visibility=\"true\"][highlight="
          "\"true\"][celltype=\"road\"][difficulty=\"2\"]:hover {"
          "   background-color: #5C9450;"
          "   border: 2px solid #4A8FDC;"
          "}")
          .arg(QString::fromStdString(player_css))
          .arg(QString::fromStdString(enemy_css))
          .arg(QString::fromStdString(friend_css))
          .arg(QString::fromStdString(wall_css))
          .arg(QString::fromStdString(road1_css))
          .arg(QString::fromStdString(road2_css))
          .arg(QString::fromStdString(factory_css));

  ui->centralwidget->setStyleSheet(qss);
}