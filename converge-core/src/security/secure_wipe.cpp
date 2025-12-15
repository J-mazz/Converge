#if CONVERGE_USE_MODULES
module;

#include <cstddef>
#include <cstdint>
#include <cstring>

module converge.security.secure_wipe;
#else
#include "converge/security/secure_wipe.hpp"

#include <cstring>
#endif

namespace converge::security {

void secure_wipe_bytes(std::uint8_t* data, std::size_t size) {
  if (!data || size == 0) {
    return;
  }

#if defined(__STDC_LIB_EXT1__)
  // If memset_s is available, it is the best option.
  (void)std::memset_s(data, size, 0, size);
#else
  // Best-effort: use volatile pointer to discourage optimization.
  volatile std::uint8_t* p = data;
  for (std::size_t i = 0; i < size; ++i) {
    p[i] = 0;
  }
#endif
}

} // namespace converge::security
