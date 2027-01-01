module;

#include <cassert>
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

  size_t operator()(std::string_view str) const noexcept {
    std::hash<std::string_view> hash;

    return hash(str);
  }
};

template <typename T>
class ScopeMngr {
 public:
  ScopeMngr() : scopes_(1) {}
  ScopeMngr(const ScopeMngr&) = delete;
  ScopeMngr& operator=(const ScopeMngr&) = delete;
  ScopeMngr(ScopeMngr&&) = delete;
  ScopeMngr& operator=(ScopeMngr&&) = delete;
  ~ScopeMngr() = default;

  void CreateScope() { scopes_.emplace_back(); }
  void LeaveScope() {
    /* check if it is global scope */
    assert(scopes_.size() > 1 && "Trying to leave global scope");
    scopes_.pop_back();
  }

  T* FindId(std::string_view id) {
    for (auto it = scopes_.rbegin(); it != scopes_.rend(); ++it) {
      if (auto base_it = it->find(id); base_it != it->end())
        return &base_it->second;
    }
    return nullptr;
  }

  template <typename... Args>
  T* AddId(std::string_view id, Args&&... args) {
    auto [it, inserted] = scopes_.back().try_emplace(
        std::string{id}, std::forward<Args>(args)...);
    if (!inserted) return nullptr;
    return &(it->second);
  }

 private:
  using id_map = std::unordered_map<std::string, T, Hash, std::equal_to<>>;

  std::vector<id_map> scopes_;
};

export class Environment {
 public:
  Environment() = default;
  Environment(const Environment&) = delete;
  Environment& operator=(const Environment&) = delete;
  Environment(Environment&&) = delete;
  Environment& operator=(Environment&&) = delete;
  ~Environment() = default;

  using var_type = int;

  void CreateScope() { variables_.CreateScope(); }
  void LeaveScope() { variables_.LeaveScope(); }

  var_type* FindVar(std::string_view id) { return variables_.FindId(id); }
  var_type* AddVar(std::string_view id, int value) {
    return variables_.AddId(id, value);
  }

 private:
  ScopeMngr<var_type> variables_;
};

// RAII wrapper
export class EnvCallback {
 public:
  EnvCallback(Environment& environment)
    : environment_(environment) {

      environment_.CreateScope();
  }

  ~EnvCallback() {
    environment_.LeaveScope();
  }
 private:
  Environment& environment_;
};
}  // namespace env
