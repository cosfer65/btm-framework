#pragma once
#include <cstddef>

namespace btm
{
    struct FeatureEdge
    {
        std::size_t faceA;
        std::size_t faceB;
        std::size_t v0;   // optional: vertex indices
        std::size_t v1;
    };
}
