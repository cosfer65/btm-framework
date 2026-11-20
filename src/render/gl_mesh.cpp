#pragma once

#include "triangle.h"
#include "gl_mesh.h"
#include <vector>

#include "mesh_explicit.h"

namespace btm::graphics {
    static btm::math::fvec3 red = btm::math::fvec3(1, 0, 0);
    static btm::math::fvec3 blue = btm::math::fvec3(0, 0, 1);
    static btm::math::fvec3 green = btm::math::fvec3(0, 1, 0);
    static btm::math::fvec3 yellow = btm::math::fvec3(1, 1, 0);
    static btm::math::fvec3 magenta = btm::math::fvec3(1, 0, 1);
    static btm::math::fvec3 cyan = btm::math::fvec3(0, 1, 1);
    static btm::math::fvec3 white = btm::math::fvec3(1, 1, 1);
    static btm::math::fvec3 black = btm::math::fvec3(0, 0, 0);
    static btm::math::fvec3 gray = btm::math::fvec3(0.5f, 0.5f, 0.5f);
    static std::vector<btm::math::fvec3> colors = { red, blue, green, yellow, magenta, cyan, white, black, gray };

    template <typename T>
    T mix(T a, T b, float t) {
        return a * (1.0f - t) + b * t;
    }

    template <typename T, typename U>
    T mix(T a, T b, T c, U t)
    {
        U w1 = (U(1.0) - t) * (U(1.0) - t);
        U w2 = U(2.0) * t * (U(1.0) - t);
        U w3 = t * t;
        return a * w1 + b * w2 + c * w3;
    }

    void build_gl_mesh(const btm::mesh::MeshExplicit* mesh, gl_mesh& mdata)
    {
        bool curvatures_calculated = false;// mesh->curvatures_calculated();
        // This function converts the MeshExplicit data into a flat format suitable for OpenGL rendering.
        // It iterates over the triangles in the mesh and extracts vertex positions to fill the gl_mesh structure.
        size_t index = 0;
        // do NOT call size() on the vector all the time, as functioncalls are expensive
        // instead, store the size in a variable and use that for the loop condition
        size_t num_faces = mesh->faces.size();
        for (size_t cur_face = 0; cur_face < num_faces; ++cur_face) {
            const auto& face = mesh->faces[cur_face];
            const auto& v0 = mesh->vertices[face.v0].position;
            const auto& v1 = mesh->vertices[face.v1].position;
            const auto& v2 = mesh->vertices[face.v2].position;

            const auto& norm = face.normal;

            mdata.vertices.push_back(static_cast<float>(v0.x()));
            mdata.vertices.push_back(static_cast<float>(v0.y()));
            mdata.vertices.push_back(static_cast<float>(v0.z()));

            mdata.normals.push_back(static_cast<float>(norm.x()));
            mdata.normals.push_back(static_cast<float>(norm.y()));
            mdata.normals.push_back(static_cast<float>(norm.z()));

            if (curvatures_calculated) {
                // const auto& c0 = mesh->vertex_curvatures[face.v0];
                // mdata.add_curvature(colors[c0.curvature_map_value]);
            }

            mdata.indices.push_back(static_cast<unsigned int>(index));
            ++index;

            mdata.vertices.push_back(static_cast<float>(v1.x()));
            mdata.vertices.push_back(static_cast<float>(v1.y()));
            mdata.vertices.push_back(static_cast<float>(v1.z()));

            mdata.normals.push_back(static_cast<float>(norm.x()));
            mdata.normals.push_back(static_cast<float>(norm.y()));
            mdata.normals.push_back(static_cast<float>(norm.z()));

            if (curvatures_calculated) {
                // const auto& c1 = mesh->vertex_curvatures[face.v1];
                // mdata.add_curvature(colors[c1.curvature_map_value]);
            }

            mdata.indices.push_back(static_cast<unsigned int>(index));
            ++index;

            mdata.vertices.push_back(static_cast<float>(v2.x()));
            mdata.vertices.push_back(static_cast<float>(v2.y()));
            mdata.vertices.push_back(static_cast<float>(v2.z()));

            mdata.normals.push_back(static_cast<float>(norm.x()));
            mdata.normals.push_back(static_cast<float>(norm.y()));
            mdata.normals.push_back(static_cast<float>(norm.z()));

            if (curvatures_calculated) {
                // const auto& c2 = mesh->vertex_curvatures[face.v2];
                // mdata.add_curvature(colors[c2.curvature_map_value]);
            }

            mdata.indices.push_back(static_cast<unsigned int>(index));
            ++index;
        }
        mdata.num_vertices = mdata.vertices.size() / 3;
        mdata.num_normals = mdata.normals.size() / 3;
        mdata.num_indices = mdata.indices.size();
        mdata.num_colors = mdata.colors.size() / 3;
    }

    void build_gl_mesh(std::vector<btm::geometry::Triangle>& triangles, gl_mesh& mdata) {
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