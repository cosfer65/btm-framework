#pragma once
#include <cstdint>

namespace btm::feature_lines
{
    using FeatureId = std::uint32_t;
    constexpr FeatureId InvalidFeatureId = static_cast<FeatureId>(-1);
    enum class FeatureType
    {
        Unknown,
        Ridge,
        Valley,
        Crease
    };
    enum class FeatureStrength
    {
        Weak,
        Medium,
        Strong
    };
    enum class FeatureLineStatus
    {
        Raw,
        Consolidated,
        Representative
    };
}
