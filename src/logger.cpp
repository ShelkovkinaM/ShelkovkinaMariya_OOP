#include "logger.hpp"

void Logger::AddMessage(const std::string& message) {
  messages_.push_back(message);
}

bool Logger::IsEmpty() {
  return messages_.empty();
}

std::string Logger::GetNextMessage() {
  if (IsEmpty()) {
    return "";
  }
  std::string message = messages_.front();
  messages_.pop_front();
  return message;
}

void Logger::ClearMessages() {
  messages_.clear();
}