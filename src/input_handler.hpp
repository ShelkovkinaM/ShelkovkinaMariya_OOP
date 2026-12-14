#ifndef INPUTHANDLER_H
#define INPUTHANDLER_H
#include <QString>
#include <map>
#include <string>
#include <vector>
#include "constants.hpp"

class InputHandler {
   public:
  InputHandler();

  bool LoadConfig(const std::string& filepath);

  GameCommand GetCommand(int qtKey) const;

  QString GetErrorMessage() const { return error_message_; }

  void SetDefaultBindings();

   private:
  std::map<int, GameCommand> bindings_;
  QString error_message_;
};
#endif