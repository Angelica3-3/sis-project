#include "validator.hpp"

#include <cctype>
#include <regex>

namespace sis {

bool is_valid_id(const std::string& text, int& id_out) {
  if (text.empty() || text.size() > 9) {
    return false;
  }
  for (const char c : text) {
    if (std::isdigit(static_cast<unsigned char>(c)) == 0) {
      return false;
    }
  }
  const int value = std::stoi(text);
  if (value <= 0) {
    return false;
  }
  id_out = value;
  return true;
}

bool is_valid_name(const std::string& text) {
  if (text.empty() || text.size() > 50 || text.front() == ' ') {
    return false;
  }
  for (const char c : text) {
    const auto u = static_cast<unsigned char>(c);
    // letters, UTF-8 bytes (e.g. Turkish characters), space, hyphen, apostrophe
    const bool ok = std::isalpha(u) != 0 || u >= 0x80 || c == ' ' || c == '-' ||
                    c == '\'';
    if (!ok) {
      return false;
    }
  }
  return true;
}

bool is_valid_department(const std::string& text) {
  if (text.size() < 2 || text.size() > 20) {
    return false;
  }
  for (const char c : text) {
    if (std::isalnum(static_cast<unsigned char>(c)) == 0 && c != '-') {
      return false;
    }
  }
  return true;
}

bool is_valid_email(const std::string& text) {
  static const std::regex pattern(
      R"(^[A-Za-z0-9._%+-]+@[A-Za-z0-9.-]+\.[A-Za-z]{2,}$)");
  return text.size() <= 100 && std::regex_match(text, pattern);
}

}  // namespace sis
