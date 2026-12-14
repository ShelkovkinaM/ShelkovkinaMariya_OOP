#ifndef COORDINATES_H
#define COORDINATES_H

class Coordinates {
   private:
  int x_;
  int y_;

   public:
  Coordinates(int x_value, int y_value);

  void SetX(int x_value);
  void SetY(int y_value);
  void SetXY(int x_value, int y_value);

  int GetX();
  int GetY();

  bool operator==(const Coordinates& other) const;
  bool operator!=(const Coordinates& other) const;

  Coordinates operator+(const Coordinates& other) const;
  Coordinates operator-(const Coordinates& other) const;

  void ReduceX(int value);
  void ReduceY(int value);
  void IncreaseX(int value);
  void IncreaseY(int value);
};
#endif