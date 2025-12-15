#pragma once

#if CONVERGE_USE_MODULES
import converge.security.secure_wipe;
#else

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace converge::security {

// Best-effort sensitive memory wipe.
// Note: true guaranteed scrubbing is platform/allocator dependent.
void secure_wipe_bytes(std::uint8_t* data, std::size_t size);

inline void secure_wipe(std::string& s) {
  if (s.empty()) {
    return;
  }
  secure_wipe_bytes(reinterpret_cast<std::uint8_t*>(s.data()), s.size());
  s.clear();
  s.shrink_to_fit();
}

inline void secure_wipe(std::vector<std::uint8_t>& v) {
  if (v.empty()) {
    return;
  }
  secure_wipe_bytes(v.data(), v.size());
  v.clear();
  v.shrink_to_fit();
}

} // namespace converge::security

#endif
