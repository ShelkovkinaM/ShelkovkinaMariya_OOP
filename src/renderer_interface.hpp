#ifndef RENDERINTERFACE_H
#define RENDERINTERFACE_H
#include <string>

struct CellStyle {
  std::string text;
  std::string font_color;
  std::string bg_color;
};

class RendererInterface {
   public:
  virtual ~RendererInterface() = default;

  virtual std::string GetPlayerCss() = 0;
  virtual std::string GetEnemyCss() = 0;
  virtual std::string GetFriendCss() = 0;

  virtual std::string GetWallCss() = 0;
  virtual std::string GetFactoryCss() = 0;
  virtual std::string GetRoadCss(int difficulty) = 0;

  virtual std::string GetPlayerSymbol() = 0;
  virtual std::string GetEnemySymbol() = 0;
  virtual std::string GetFriendSymbol() = 0;
};
#endif