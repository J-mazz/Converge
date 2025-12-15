module;

// NOTE: Standard library modules support is still uneven across toolchains.
// We intentionally use headers here for maximum portability.
#include <cstdint>

export module converge.types;

export namespace converge {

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
