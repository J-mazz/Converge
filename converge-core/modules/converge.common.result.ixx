module;

// Prefer headers for portability; std modules are not consistently available.
#include <string>
#include <utility>

export module converge.common.result;

export namespace converge::common {

template <typename T>
struct Result {
  bool ok = false;
  T value{};
  std::string error;

  static Result success(T v) {
    Result r;
    r.ok = true;
    r.value = std::move(v);
    return r;
  }

  static Result failure(std::string msg) {
    Result r;
    r.ok = false;
    r.error = std::move(msg);
    return r;
  }
};

template <>
struct Result<void> {
  bool ok = false;
  std::string error;

  static Result success() {
    Result r;
    r.ok = true;
    return r;
  }

  static Result failure(std::string msg) {
    Result r;
    r.ok = false;
    r.error = std::move(msg);
    return r;
  }
};

} // namespace converge::common
