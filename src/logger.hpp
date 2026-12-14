#ifndef LOGGER_H
#define LOGGER_H
#include <deque>
#include <string>

class Logger {
   private:
  std::deque<std::string> messages_;

   public:
  Logger() = default;
  bool IsEmpty();
  void AddMessage(const std::string& message);
  std::string GetNextMessage();
  void ClearMessages();
};
#endif