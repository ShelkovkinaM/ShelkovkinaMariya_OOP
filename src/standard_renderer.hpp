#ifndef STANDARTRENDER_H
#define STANDARTRENDER_H
#include "renderer_interface.hpp"

class StandardRenderer : public RendererInterface {
   public:
  std::string GetPlayerCss() override;
  std::string GetEnemyCss() override;
  std::string GetFriendCss() override;

  std::string GetWallCss() override;
  std::string GetFactoryCss() override;

  std::string GetRoadCss(int difficulty) override;

  std::string GetPlayerSymbol() override;
  std::string GetEnemySymbol() override;
  std::string GetFriendSymbol() override;
};
#endif