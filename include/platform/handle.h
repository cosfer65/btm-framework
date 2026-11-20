#pragma once

#include "types.h"

namespace btm::platform {
    using GenericHandle = _UINT32;
    // Define specific handle types for different resources
    using BufferHandle = GenericHandle;
    using VertexArrayHandle = GenericHandle;
    using ShaderHandle = GenericHandle;  // shaders are defined in btm namespace, but we can use the same handle type here for consistency
}
