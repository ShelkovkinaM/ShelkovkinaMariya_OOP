#include "field.hpp"
#include <stdexcept>

Field::Field(int width_value, int height_value,
             std::vector<std::vector<int>> crossability_values)
    : width_(width_value), height_(height_value) {
  if (width_value <= 0 || height_value <= 0 || width_value > 15 ||
      height_value > 15) {
    throw std::invalid_argument("Invalid sizes value.");
  }
  status_factory_ = new StatusFactory();
  cells_.reserve(height_);

  for (int y = 0; y < height_; y++) {
    std::vector<Cell> row;
    row.reserve(width_);
    for (int x = 0; x < width_; x++) {
      if (crossability_values[y][x] != 0 && crossability_values[y][x] != 1) {
        throw std::invalid_argument("Invalid crossability value.");
      }
      row.emplace_back(x, y, crossability_values[y][x]);
      row[x].SetStatuses(status_factory_->GenerateRandomStatuses());
      row[x].SetItems(status_factory_->GenerateRandomItemStatuses());
    }
    cells_.push_back(std::move(row));
  }
};

Field::~Field() {
  delete status_factory_;
}

int Field::GetWidth() {
  return width_;
};

int Field::GetHeight() {
  return height_;
};

std::vector<std::vector<int>> Field::GetCellsCrossabilities() {
  std::vector<std::vector<int>> res(height_, std::vector<int>(width_));
  ;

  for (int y = 0; y < height_; y++) {
    for (int x = 0; x < width_; x++) {
      res[y][x] = (FindCellByCoordinates(Coordinates(x, y)).GetCrossability());
    }
  }
  return res;
};

std::vector<std::vector<int>> Field::GetCellsDifficulties() {
  std::vector<std::vector<int>> res(height_, std::vector<int>(width_));
  ;

  for (int y = 0; y < height_; y++) {
    for (int x = 0; x < width_; x++) {
      res[y][x] = (GetCellDifficulty(Coordinates(x, y)));
    }
  }
  return res;
};

Cell& Field::FindCellByCoordinates(Coordinates coordinates_value) {
  if (!CoordinatesInField(coordinates_value)) {
    throw std::invalid_argument("Invalid coordinates.");
  }
  return cells_[coordinates_value.GetY()][coordinates_value.GetX()];
};

bool Field::CoordinatesInField(Coordinates coordinates_value) {
  return (coordinates_value.GetX() < width_) &&
         (coordinates_value.GetY() < height_) &&
         (coordinates_value.GetX() >= 0) && (coordinates_value.GetY() >= 0);
};

bool Field::IsAllowedToMoveToCell(Coordinates coordinates_value) {
  if (!CoordinatesInField(coordinates_value))
    return false;
  return FindCellByCoordinates(coordinates_value).GetCrossability() == 1;
};

int Field::GetCellDifficulty(Coordinates coordinates_value) {
  if (!CoordinatesInField(coordinates_value))
    return 0;
  return FindCellByCoordinates(coordinates_value).GetDifficulty();
}

void Field::SetCellsCrossability(Coordinates coordinates, int crossability) {
  FindCellByCoordinates(coordinates).SetCrossability(crossability);
}