module;

#include <string>
#include <string_view>
#include <functional>
#include <unordered_map>

export module environment;

import exceptions;

namespace env {

class Hash {
 public:

  using is_transparent = void;

  size_t operator()(std::string_view str) const {
    std::hash<std::string_view> hash;

    return hash(str);
  }
};

export class Environment {
 public:
  Environment() = default;

  // std::string_view + transparent comparator
  int& operator[](std::string_view key) & {
    auto value_it = var_table.find(key);

    if (value_it != var_table.end()) {
      return value_it->second;
    }

    throw exception::ParaCLError{"Variable is not declared!"};
  }

  const int& operator[](std::string_view key) const & {
    auto value_it = var_table.find(key);

    if (value_it != var_table.end()) {
      return value_it->second;
    }

    throw exception::ParaCLError{"Variable is not declared!"};
  }

 private:
  std::unordered_map<std::string, int, Hash, std::equal_to<>> var_table;
};

}  // namespace env
