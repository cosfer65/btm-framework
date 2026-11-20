#pragma once

#include <string>
#include <vector>

namespace btm::mesh {
    struct MeshHalfEdge;
    class MeshExplicit;

    bool load_obj(const std::string& fnm, std::vector<MeshHalfEdge*>& meshes);
    bool load_obj(const std::string& fnm, std::vector<MeshExplicit*>& meshes);
}
