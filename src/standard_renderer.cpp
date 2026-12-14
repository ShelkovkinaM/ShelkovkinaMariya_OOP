#include "standard_renderer.hpp"

std::string StandardRenderer::GetPlayerCss() {
  return "color: #1A5FB4;";
}
std::string StandardRenderer::GetEnemyCss() {
  return "color: #B00020;";
}
std::string StandardRenderer::GetFriendCss() {
  return "color: #1A7A1A;";
}

std::string StandardRenderer::GetWallCss() {
  return "background-color: #4A4A4A; border: 2px solid #2B2B2B;";
}
std::string StandardRenderer::GetFactoryCss() {
  return "background-color: #b10bcb; border: 2px solid #200151;";
}

std::string StandardRenderer::GetRoadCss(int difficulty) {
  if (difficulty == 1)
    return "background-color: #9BC48F; border: 2px solid #6B9E64;";
  return "background-color: #6FA862; border: 2px solid #4A7A40;";
}

std::string StandardRenderer::GetPlayerSymbol() {
  return "P";
}
std::string StandardRenderer::GetEnemySymbol() {
  return "R";
}
std::string StandardRenderer::GetFriendSymbol() {
  return "R";
}