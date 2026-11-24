#pragma once

#include <vector>
#include "vector.h"

namespace btm::mesh {
    class IMeshSource;
}
namespace btm::geometry {
    struct Triangle;
}

namespace btm::graphics {
    struct gl_mesh {
        size_t num_vertices = 0;                ///< Number of vertices in the mesh.
        size_t num_normals = 0;                 ///< Number of normals in the mesh.
        size_t num_indices = 0;                 ///< Number of indices in the mesh.
        size_t num_colors = 0;                  ///< Number of colors values (if available).[can be used for per vertex color support]
        std::vector<float> vertices;            ///< Flat array of meshVertex positions (x, y, z).
        std::vector<float> normals;             ///< Flat array of normal vectors (x, y, z).
        std::vector<float> colors;              ///< Optional array of color values per meshVertex (if available). [per vertex color support]
        std::vector<unsigned int> indices;      ///< Indices defining mesh faces.

        int add_vertex(const btm::math::fvec3& v) {
            vertices.push_back(v.x());
            vertices.push_back(v.y());
            vertices.push_back(v.z());
            // divide to get to the number of vertices, not the number of floats
            num_vertices = vertices.size()/3;
            return (int)(num_vertices - 1);
        }
        int add_indices(unsigned int i1, unsigned int i2, unsigned int i3) {
            indices.push_back(i1);
            indices.push_back(i2);
            indices.push_back(i3);
            num_indices = indices.size();
            return (int)(num_indices - 1);
        }
        int add_indices(unsigned int i1, unsigned int i2) {
            indices.push_back(i1);
            indices.push_back(i2);
            num_indices = indices.size();
            return (int)(num_indices - 1);
        }
        int add_index(unsigned int i1) {
            indices.push_back(i1);
            num_indices = indices.size();
            return (int)(num_indices - 1);
        }
        int add_normal(const btm::math::fvec3& n) {
            normals.push_back(n.x());
            normals.push_back(n.y());
            normals.push_back(n.z());
            num_normals = normals.size() / 3;
            return (int)(num_normals - 1);
        }
        int add_color(const btm::math::fvec3& c) {
            colors.push_back(c.x());
            colors.push_back(c.y());
            colors.push_back(c.z());
            num_colors = colors.size() / 3;
            return (int)(num_colors - 1);
        }
    };

    void build_gl_mesh(const btm::mesh::IMeshSource& mesh, gl_mesh& mdata);
    void build_gl_mesh(const std::vector<btm::geometry::Triangle>& triangles, gl_mesh& mdata);
}
