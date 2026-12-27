module;

#include <iostream>
#include <source_location>
#include <stdexcept>
#include <utility>

export module exceptions;

namespace exception {

export class ParaCLError : public std::runtime_error {
 public:
  const std::source_location& GetLocation() const { return location_; };

 protected:
  ParaCLError(const char* message, std::source_location location)
      : std::runtime_error(message), location_(std::move(location)) {}

 private:
  std::source_location location_;
};

export class InterpError : public ParaCLError {
 public:
  explicit InterpError(const char* message, std::source_location location =
                                                std::source_location::current())
      : ParaCLError(message, std::move(location)) {}
};

export class FileError : public ParaCLError {
 public:
  explicit FileError(const char* message, std::source_location location =
                                              std::source_location::current())
      : ParaCLError(message, std::move(location)) {}
};

export class EnvError : public ParaCLError {
 public:
  explicit FileError(const char* message, std::source_location location =
                                              std::source_location::current())
      : ParaCLError(message, std::move(location)) {}
};
}  // namespace exception
