#ifndef FIELD_H
#define FIELD_H
#include <iostream>
#include <vector>
#include "cell.hpp"
#include "status_factory.hpp"

class Field {
   private:
  std::vector<std::vector<Cell>> cells_;
  int width_;
  int height_;
  StatusFactory* status_factory_;

   public:
  Field(int width_value, int height_value,
        std::vector<std::vector<int>> crossability_values);
  ~Field();

  int GetWidth();
  int GetHeight();
  std::vector<std::vector<int>> GetCellsCrossabilities();
  std::vector<std::vector<int>> GetCellsDifficulties();

  void SetCellsCrossability(Coordinates coordinates, int crossability);

  Cell& FindCellByCoordinates(Coordinates coordinates_value);

  bool CoordinatesInField(Coordinates coordinates_value);

  bool IsAllowedToMoveToCell(Coordinates coordinates_value);
  int GetCellDifficulty(Coordinates coordinates_value);
};
#endif