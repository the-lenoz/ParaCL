module;

#include <iostream>
#include <source_location>
#include <stdexcept>
#include <utility>

export module exceptions;

namespace exception {

export enum class ErrorCode {
  kCorrect = 0,
  kZeroDiv = 1,
  kOpenStream = 2,
  kInputFlags = 3,
  kInputData = 4
};

export class ParaCLError : public std::runtime_error {
 public:
  const std::source_location& GetLocation() const { return location_; };

 protected:
  ParaCLError(const char* message, std::source_location location)
      : std::runtime_error(message), location_(std::move(location)) {}

  void Log(const std::source_location location =
               std::source_location::current()) const {
    std::cout << "file: " << location.file_name() << " (" << location.line()
              << " : " << location.column() << ")\n"
              << "function: " << location.function_name();
  }

export class FileError : public ParaCLError {
 public:
  explicit FileError(const char* message, std::source_location location =
                                              std::source_location::current())
      : ParaCLError(message, std::move(location)) {}
};
}  // namespace exception
