#pragma once
#include <cstdint>
#include <limits>
#include <utility>

namespace btm {
    using index_t = std::uint32_t;
    static constexpr index_t invalid = std::numeric_limits<index_t>::max();

    using _UINT32 = std::uint32_t;
    using _UINT64 = std::uint64_t;
    using _INT64 = std::int64_t;
    using _INT32 = std::int32_t;
    using _UINT = unsigned int;

    // edge key is a unique identifier for an edge, constructed from the two vertex indices of the edge.
    using edge_key = _UINT64;
    inline edge_key make_edge_key(_UINT32 v0, _UINT32 v1) {
        if (v0 > v1) std::swap(v0, v1);
        return (static_cast<edge_key>(v0) << 32) | static_cast<edge_key>(v1);
    }
}
