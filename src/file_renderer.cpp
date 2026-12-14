#include "file_renderer.hpp"

std::string FileRenderer::GetColor(const std::string& entity,
                                   const std::string& key,
                                   const std::string& default_color) {
  if (config_.contains(entity) && config_[entity].contains(key)) {
    return config_[entity][key].get<std::string>();
  }
  return default_color;
}

FileRenderer::FileRenderer(const std::string& filepath) {
  std::ifstream file(filepath);
  if (file.is_open()) {
    file >> config_;
  }
}

std::string FileRenderer::GetPlayerCss() {
  return "color: " + GetColor("player", "font_color", "#1A5FB4") + ";";
}
std::string FileRenderer::GetEnemyCss() {
  return "color: " + GetColor("enemy", "font_color", "#B00020") + ";";
}
std::string FileRenderer::GetFriendCss() {
  return "color: " + GetColor("friend", "font_color", "#1A7A1A") + ";";
}

std::string FileRenderer::GetWallCss() {
  return "background-color: " + GetColor("wall", "bg_color", "#4A4A4A") + ";";
}
std::string FileRenderer::GetFactoryCss() {
  return "background-color: " + GetColor("factory", "bg_color", "#b10bcb") +
         ";";
}
std::string FileRenderer::GetRoadCss(int difficulty) {
  std::string key = (difficulty == 1) ? "road_1" : "road_2";
  return "background-color: " + GetColor(key, "bg_color", "#9BC48F") + ";";
}

std::string FileRenderer::GetPlayerSymbol() {
  return (config_.contains("player") && config_["player"].contains("text"))
             ? config_["player"]["text"].get<std::string>()
             : "P";
}
std::string FileRenderer::GetEnemySymbol() {
  return (config_.contains("enemy") && config_["enemy"].contains("text"))
             ? config_["enemy"]["text"].get<std::string>()
             : "R";
}
std::string FileRenderer::GetFriendSymbol() {
  return (config_.contains("friend") && config_["friend"].contains("text"))
             ? config_["friend"]["text"].get<std::string>()
             : "R";
}