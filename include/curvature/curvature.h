#pragma once

#include "curvature_definitions.h"

namespace btm::mesh {
    class IMeshSource;
}

namespace btm::curvature
{
    
    // Compute per-vertex curvature for a triangle mesh.
    // Assumes Mesh provides positions, faces, and adjacency.
    int compute_curvatures(btm::mesh::IMeshSource& mesh, CurvatureField& curvatures, FaceCurvatureField& face_curvatures);
 }
