#include "coordinates.hpp"

Coordinates::Coordinates(int x_value, int y_value)
    : x_{x_value}, y_{y_value} {};

void Coordinates::SetX(int x_value) {
  x_ = x_value;
};

void Coordinates::SetY(int y_value) {
  y_ = y_value;
};

void Coordinates::SetXY(int x_value, int y_value) {
  SetX(x_value);
  SetY(y_value);
};

int Coordinates::GetX() {
  return x_;
};

int Coordinates::GetY() {
  return y_;
};

bool Coordinates::operator==(const Coordinates& other) const {
  return (x_ == other.x_ && y_ == other.y_);
};

bool Coordinates::operator!=(const Coordinates& other) const {
  return !(*this == other);
};

Coordinates Coordinates::operator+(const Coordinates& other) const {
  return Coordinates(x_ + other.x_, y_ + other.y_);
};

Coordinates Coordinates::operator-(const Coordinates& other) const {
  return Coordinates(x_ - other.x_, y_ - other.y_);
};

void Coordinates::ReduceX(int value) {
  x_ -= value;
};

void Coordinates::ReduceY(int value) {
  y_ -= value;
};

void Coordinates::IncreaseX(int value) {
  x_ += value;
};

void Coordinates::IncreaseY(int value) {
  y_ += value;
};