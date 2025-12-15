#pragma once

// Transitional header for users that are not yet on C++20 modules.
//
// - When modules are enabled (and supported), import the module.
// - Otherwise, provide a header-based definition with identical API.

#if CONVERGE_USE_MODULES
import converge.types;
#else

#include <cstdint>

namespace converge {

    enum class ModuleCategory : std::uint8_t {
        FINANCE,
        SOCIAL,
        CALENDAR,
        NEWS
    };

    enum class NodeType : std::uint16_t {
        // Finance
        FIN_SYNC_PLAID      = 0x1001,
        FIN_CHECK_CREDIT    = 0x1002,

        // Social
        SOC_FETCH_FEED      = 0x2001
    };

    enum class Priority : std::uint8_t {
        BACKGROUND = 0,
        LOW        = 1,
        NORMAL     = 5,
        CRITICAL   = 10
    };

} // namespace converge

#endif
