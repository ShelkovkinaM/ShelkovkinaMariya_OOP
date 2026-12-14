#ifndef FILERENDER_H
#define FILERENDER_H
#include <fstream>
#include <iostream>
#include "nlohmann/json.hpp"
#include "renderer_interface.hpp"

class FileRenderer : public RendererInterface {
   private:
  nlohmann::json config_;

  std::string GetColor(const std::string& entity, const std::string& key,
                       const std::string& default_color);

   public:
  FileRenderer(const std::string& filepath);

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