#include "cell.hpp"
#include <random>
#include <stdexcept>
#include "constants.hpp"

Cell::Cell(int x_coord, int y_coord, int crossability_value)
    : coordinates_(x_coord, y_coord),
      crossability_(crossability_value),
      visibility_(false) {
  if (crossability_ == WALL)
    difficulty_ = 0;
  else {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::discrete_distribution<int> distrib({85, 15});
    difficulty_ = distrib(gen) + 1;
  }
};

Cell::~Cell() {
  for (int i = statuses_.size() - 1; i >= 0; i--) {
    delete statuses_[i];
  }
  for (int i = items_.size() - 1; i >= 0; i--) {
    delete items_[i];
  }
}

void Cell::SetCrossability(int crossability_value) {
  if (!(crossability_value == WALL || crossability_value == ROAD)) {
    throw std::invalid_argument("Invalid crossability value.");
  }
  crossability_ = crossability_value;
};

void Cell::SetVisibility(int visibility_value) {
  if (!(visibility_value == INVISIBLE || visibility_value == VISIBLE)) {
    throw std::invalid_argument("Invalid visibility value.");
  }
  visibility_ = (visibility_value == VISIBLE);
}

void Cell::SetStatuses(std::vector<StatusInterface*> statuses) {
  statuses_ = statuses;
}

int Cell::GetXCoordinate() {
  return coordinates_.GetX();
};

int Cell::GetYCoordinate() {
  return coordinates_.GetY();
};

int Cell::GetCrossability() {
  return crossability_;
};

bool Cell::GetVisibility() {
  return visibility_;
}

int Cell::GetDifficulty() {
  return difficulty_;
};

int Cell::GetNumberOfStatuses() {
  return statuses_.size();
}

std::vector<StatusInterface*> Cell::ApplyStatuses() {
  if (statuses_.size() == 0)
    return {};
  std::vector<StatusInterface*> res;
  for (int i = 0; i < statuses_.size(); i++) {
    res.push_back(statuses_[i]->GetNewCopy());
  }
  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_int_distribution<int> dist(0, statuses_.size() - 1);
  int id = dist(gen);
  delete statuses_[id];
  statuses_.erase(statuses_.begin() + id);
  return res;
}

void Cell::SetItems(std::vector<StatusInterface*> items) {
  items_ = items;
}

std::vector<StatusInterface*> Cell::GiveItems() {
  if (items_.size() == 0)
    return {};
  std::vector<StatusInterface*> res;
  for (int i = 0; i < items_.size(); i++) {
    res.push_back(items_[i]->GetNewCopy());
  }
  for (int i = items_.size() - 1; i >= 0; i--) {
    delete items_[i];
  }
  while (items_.size() != 0) {
    items_.pop_back();
  }
  return res;
}