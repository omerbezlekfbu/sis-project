#ifndef SIS_LOGGER_HPP
#define SIS_LOGGER_HPP

#include <string>

namespace sis {

enum class LogLevel { Info, Warning, Error };

// Appends a line like "2026-12-18 14:05:00 UTC [INFO] Student 1001 added"
// to the log file given in SIS_LOG_FILE (default: sis.log).
// Logging problems never stop the program.
void log(LogLevel level, const std::string& message);

}  // namespace sis

#endif  // SIS_LOGGER_HPP
