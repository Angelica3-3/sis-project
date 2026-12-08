#pragma once

#include <cstdlib>
#include <ctime>
#include <fstream>
#include <string>

namespace sis {

// Appends one line to the log file (SIS_LOG_FILE, default /tmp/sis.log).
inline void log(const std::string& level, const std::string& message) {
  const char* path = std::getenv("SIS_LOG_FILE");
  std::ofstream out(path != nullptr ? path : "/tmp/sis.log", std::ios::app);
  const std::time_t now = std::time(nullptr);
  char stamp[32];
  std::strftime(stamp, sizeof stamp, "%Y-%m-%d %H:%M:%S", std::localtime(&now));
  out << stamp << " [" << level << "] " << message << "\n";
}

}  // namespace sis
