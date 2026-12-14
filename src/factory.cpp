#include "factory.hpp"
#include <random>

Factory::Factory(int max_timer_value, int x, int y,
                 AbilityFactory* ability_factory)
    : max_timer_(max_timer_value),
      left_up_corner_position_(Coordinates(x, y)),
      ability_factory_(ability_factory) {
  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      all_coordinates_.push_back(Coordinates(x + j, y + i));
    }
  }
  possible_coordinates_.push_back(Coordinates(x - 1, y));
  possible_coordinates_.push_back(Coordinates(x - 1, y + 1));
  possible_coordinates_.push_back(Coordinates(x, y - 1));
  possible_coordinates_.push_back(Coordinates(x + 1, y - 1));
  possible_coordinates_.push_back(Coordinates(x + 2, y));
  possible_coordinates_.push_back(Coordinates(x + 2, y + 1));
  possible_coordinates_.push_back(Coordinates(x, y + 2));
  possible_coordinates_.push_back(Coordinates(x + 1, y + 2));
};

Coordinates Factory::GetLeftUpCoordinates() {
  return left_up_corner_position_;
};

std::vector<Coordinates> Factory::GetAllCoordinates() {
  return all_coordinates_;
};

int Factory::GetTimer() {
  return max_timer_;
};

Robot* Factory::GenerateRobot() {
  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_int_distribution<int> distrib(0, 7);
  int id = distrib(gen);
  Coordinates new_coords = possible_coordinates_[id];
  return new Robot(5, 1, 5, 1, 0, new_coords.GetX(), new_coords.GetY(), 1,
                   ability_factory_);
};
