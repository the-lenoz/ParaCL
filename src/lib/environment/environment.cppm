module;

#include <functional>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

export module environment;
import exceptions;

namespace env {

struct Hash {
  using is_transparent = void;

  size_t operator()(std::string_view str) const {
    std::hash<std::string_view> hash;

    return hash(str);
  }
};

template <typename T>
class VarScopeMngr {
 public:
  void CreateScope() { scopes_.emplace_back(); }
  void LeaveScope() {
    /* check if it is global scope */
    if (scopes_.size() == 1) {
      throw exception::EnvError("Trying to leave global scope!");
    }
    scopes_.pop_back();
  }

  T* FindId(std::string_view id) {
    for (auto end = scopes_.rend(), it = scopes_.rbegin(); it != end; ++it) {
      if (auto base_it = it->find(id); base_it != it->end())
        return &base_it->second;
    }
    throw exception::EnvError("Variable is not declared!");
  }

  template <typename... Args>
  T* AddId(std::string_view id, Args&&... args) {
    auto [it, inserted] = scopes_.back().try_emplace(
        std::string{id}, std::forward<Args>(args)...);
    if (!inserted) throw exception::EnvError("Variable is redeclared!");
    return &(it->second);
  }

 private:
  using id_map = std::unordered_map<std::string, T, Hash, std::equal_to<>>;

  std::vector<id_map> scopes_{{}};
};

export class Environment {
 public:
  Environment() = default;
  using var_type = int;

  void CreateScope() { variables_.CreateScope(); }
  void LeaveScope() { variables_.LeaveScope(); }

  var_type* GetVar(std::string_view id) { return variables_.FindId(id); }

  var_type* AddVar(std::string_view id, int value) {
    return variables_.AddId(id, value);
  }

 private:
  VarScopeMngr<var_type> variables_;
};

}  // namespace env
