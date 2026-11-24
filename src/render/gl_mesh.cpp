#pragma once

#include "triangle.h"
#include "gl_mesh.h"
#include <vector>

#include "mesh_commons.h"

namespace btm::graphics {

    void build_gl_mesh(const btm::mesh::IMeshSource& mesh, gl_mesh& mdata)
    {
        // This function converts the MeshExplicit data into a flat format suitable for OpenGL rendering.
        // It iterates over the triangles in the mesh and extracts vertex positions to fill the gl_mesh structure.
        size_t index = 0;
        // do NOT call size() on the vector all the time, as functioncalls are expensive
        // instead, store the size in a variable and use that for the loop condition
        size_t num_faces = mesh.num_faces();
        for (size_t cur_face = 0; cur_face < num_faces; ++cur_face) {
            const auto face = mesh.face(cur_face);
            const auto& v0 = mesh.vertex((size_t)face->v0)->position;
            const auto& v1 = mesh.vertex((size_t)face->v1)->position;
            const auto& v2 = mesh.vertex((size_t)face->v2)->position;

            const auto& norm = face->normal;

            mdata.vertices.push_back(static_cast<float>(v0.x()));
            mdata.vertices.push_back(static_cast<float>(v0.y()));
            mdata.vertices.push_back(static_cast<float>(v0.z()));

            mdata.normals.push_back(static_cast<float>(norm.x()));
            mdata.normals.push_back(static_cast<float>(norm.y()));
            mdata.normals.push_back(static_cast<float>(norm.z()));

            mdata.indices.push_back(static_cast<unsigned int>(index));
            ++index;

            mdata.vertices.push_back(static_cast<float>(v1.x()));
            mdata.vertices.push_back(static_cast<float>(v1.y()));
            mdata.vertices.push_back(static_cast<float>(v1.z()));

            mdata.normals.push_back(static_cast<float>(norm.x()));
            mdata.normals.push_back(static_cast<float>(norm.y()));
            mdata.normals.push_back(static_cast<float>(norm.z()));

            mdata.indices.push_back(static_cast<unsigned int>(index));
            ++index;

            mdata.vertices.push_back(static_cast<float>(v2.x()));
            mdata.vertices.push_back(static_cast<float>(v2.y()));
            mdata.vertices.push_back(static_cast<float>(v2.z()));

            mdata.normals.push_back(static_cast<float>(norm.x()));
            mdata.normals.push_back(static_cast<float>(norm.y()));
            mdata.normals.push_back(static_cast<float>(norm.z()));

            mdata.indices.push_back(static_cast<unsigned int>(index));
            ++index;
        }
        mdata.num_vertices = mdata.vertices.size() / 3;
        mdata.num_normals = mdata.normals.size() / 3;
        mdata.num_indices = mdata.indices.size();
        mdata.num_colors = mdata.colors.size() / 3;
    }

    void build_gl_mesh(const std::vector<btm::geometry::Triangle>& triangles, gl_mesh& mdata) {
        size_t index = 0;
        size_t num_faces = triangles.size();
        for (size_t cur_face = 0; cur_face < num_faces; ++cur_face) {
            const auto& face = triangles[cur_face];
            const auto& v0 = face.a;
            const auto& v1 = face.b;
            const auto& v2 = face.c;

            const auto norm = normal(face);

            mdata.vertices.push_back(static_cast<float>(v0.x()));
            mdata.vertices.push_back(static_cast<float>(v0.y()));
            mdata.vertices.push_back(static_cast<float>(v0.z()));

            mdata.normals.push_back(static_cast<float>(norm.x()));
            mdata.normals.push_back(static_cast<float>(norm.y()));
            mdata.normals.push_back(static_cast<float>(norm.z()));

            mdata.indices.push_back(static_cast<unsigned int>(index));
            ++index;

            mdata.vertices.push_back(static_cast<float>(v1.x()));
            mdata.vertices.push_back(static_cast<float>(v1.y()));
            mdata.vertices.push_back(static_cast<float>(v1.z()));

            mdata.normals.push_back(static_cast<float>(norm.x()));
            mdata.normals.push_back(static_cast<float>(norm.y()));
            mdata.normals.push_back(static_cast<float>(norm.z()));

            mdata.indices.push_back(static_cast<unsigned int>(index));
            ++index;

            mdata.vertices.push_back(static_cast<float>(v2.x()));
            mdata.vertices.push_back(static_cast<float>(v2.y()));
            mdata.vertices.push_back(static_cast<float>(v2.z()));

            mdata.normals.push_back(static_cast<float>(norm.x()));
            mdata.normals.push_back(static_cast<float>(norm.y()));
            mdata.normals.push_back(static_cast<float>(norm.z()));

            mdata.indices.push_back(static_cast<unsigned int>(index));
            ++index;
        }
        mdata.num_vertices = mdata.vertices.size() / 3;
        mdata.num_normals = mdata.normals.size() / 3;
        mdata.num_indices = mdata.indices.size();
        mdata.num_colors = mdata.colors.size() / 3;
    }

}