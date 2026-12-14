#ifndef CELL_H
#define CELL_H
#include "coordinates.hpp"
#include "status_factory.hpp"
#include "status_interface.hpp"

class Cell {
   private:
  Coordinates coordinates_;
  int crossability_;
  bool visibility_;
  int difficulty_;
  std::vector<StatusInterface*> statuses_;
  std::vector<StatusInterface*> items_;

   public:
  Cell(int x_coord, int y_coord, int crossability_value);
  ~Cell();

  void SetCrossability(int crossability_value);
  void SetVisibility(int visibility_value);
  void SetStatuses(std::vector<StatusInterface*> statuses);

  int GetXCoordinate();
  int GetYCoordinate();
  int GetCrossability();
  bool GetVisibility();
  int GetDifficulty();

  int GetNumberOfStatuses();

  std::vector<StatusInterface*> ApplyStatuses();
  void SetItems(std::vector<StatusInterface*> items);
  std::vector<StatusInterface*> GiveItems();
};

#endif