#include "curvature_field.h"

#include <queue>
#include <vector>
#include <algorithm>

#include "vector.h"
#include "mesh_explicit.h"

namespace btm::curvature
{
    struct VertexSeed {
        int vertex;
        double anisotropy;
        bool operator<(const VertexSeed& rhs) const {
            return anisotropy < rhs.anisotropy;
        }
    };

    static btm::math::dvec3 project_to_tangent(const btm::math::dvec3& v, const btm::math::dvec3& n)
    {
        return btm::math::normalize(v - btm::math::dot(v, n) * n);
    }

    static btm::math::dvec3 orthogonal_vector(const btm::math::dvec3& n)
    {
        if (std::abs(n.x()) < 0.9)
            return btm::math::normalize(btm::math::cross(n, btm::math::dvec3(1, 0, 0)));
        return btm::math::normalize(btm::math::cross(n, btm::math::dvec3(0, 1, 0)));
    }

    // Rodrigues Rotation
    static btm::math::dvec3 rotate_rodrigues(const btm::math::dvec3& v, const btm::math::dvec3& axis, double angle)
    {
        double c = std::cos(angle);
        double s = std::sin(angle);
        return v * c + btm::math::cross(axis, v) * s + axis * btm::math::dot(axis, v) * (1.0 - c);
    }

    static btm::math::dvec3 transport_direction(const btm::math::dvec3& direction, const btm::math::dvec3& normal0, const btm::math::dvec3& normal1)
    {
        constexpr double eps = 1e-8;
        btm::math::dvec3 d = project_to_tangent(direction, normal0);
        double c = btm::math::dot(normal0, normal1);
        if (c > 1.0)
            c = 1.0;
        if (c < -1.0)
            c = -1.0;
        //
        // same normal
        //
        if (c > 1.0 - eps)
        {
            return project_to_tangent(d, normal1);
        }
        //
        // opposite normals
        //
        if (c < -1.0 + eps)
        {
            btm::math::dvec3 axis = orthogonal_vector(normal0);
            btm::math::dvec3 result = rotate_rodrigues(d, axis, M_PI);
            return project_to_tangent(result, normal1);
        }
        btm::math::dvec3 axis = btm::math::cross(normal0, normal1);
        double len = axis.length();
        if (len < eps)
        {
            return project_to_tangent(d, normal1);
        }
        axis = axis / len;
        double angle = std::acos(c);
        btm::math::dvec3 result = rotate_rodrigues(d, axis, angle);
        return project_to_tangent(result, normal1);
    }

    void orient_field(const btm::mesh::IMeshSource& mesh, std::vector<btm::math::dvec3>& dir1, std::vector<btm::math::dvec3>& dir2,
        const std::vector<double>& k1, const std::vector<double>& k2, double anisotropyThreshold)
    {
        const int nv = mesh.num_vertices();
        if (dir1.size() != nv || dir2.size() != nv || k1.size() != nv || k2.size() != nv)
        {
            return;
        }

        //------------------------------------------------------
        // Compute anisotropy
        //------------------------------------------------------
        std::vector<double> anisotropy(nv);
        for (int i = 0; i < nv; ++i)
        {
            anisotropy[i] = std::abs(k1[i] - k2[i]);
        }

        //------------------------------------------------------
        // Sort seeds from strongest anisotropy
        //------------------------------------------------------
        std::vector<VertexSeed> seeds;
        seeds.reserve(nv);
        for (int i = 0; i < nv; ++i)
        {
            if (anisotropy[i] > anisotropyThreshold)
            {
                seeds.push_back({ i, anisotropy[i] });
            }
        }
        std::sort(seeds.rbegin(), seeds.rend());

        //------------------------------------------------------
        // Orientation state
        //------------------------------------------------------
        std::vector<bool> visited(nv, false);

        //------------------------------------------------------
        // Multi-seed BFS
        //------------------------------------------------------
        for (const auto& seed : seeds)
        {
            const int start = seed.vertex;
            if (visited[start])
                continue;
            std::queue<int> queue;
            visited[start] = true;
            queue.push(start);
            while (!queue.empty())
            {
                int v = queue.front();
                queue.pop();
                const btm::math::dvec3& normalV = mesh.get_vertex_normal(v);
                const auto& neighbors = mesh.vertex_neighbor_vertices(v);
                for (auto nbr : neighbors)
                {
                    if (visited[nbr])
                        continue;
                    //
                    // Skip unstable vertices
                    //
                    if (anisotropy[nbr] < anisotropyThreshold)
                    {
                        continue;
                    }
                    btm::math::dvec3 transported = transport_direction(dir1[v], normalV, mesh.get_vertex_normal(nbr));
                    transported.normalize();
                    //
                    // Solve sign ambiguity
                    //
                    if (dot(transported, dir1[nbr]) < 0.0)
                    {
                        dir1[nbr] = -dir1[nbr];
                        dir2[nbr] = -dir2[nbr];
                    }
                    visited[nbr] = true;
                    queue.push(nbr);
                }
            }
        }
    }

    void orient_field(const btm::mesh::IMeshSource& mesh, CurvatureField& curvatures, double anisotropyThreshold /*= 1e-6*/) 
    {
        const int nv = mesh.num_vertices();
        if (curvatures.size() != nv)
            return;

        //------------------------------------------------------
        // Normalize everything
        //------------------------------------------------------
        for (int i = 0; i < nv; ++i)
        {
            curvatures[i].kmax_dir.normalize();
            curvatures[i].kmin_dir.normalize();
        }


        //------------------------------------------------------
        // Compute anisotropy
        //------------------------------------------------------
        std::vector<double> anisotropy(nv);
        for (int i = 0; i < nv; ++i)
        {
            anisotropy[i] = std::abs(curvatures[i].kmin - curvatures[i].kmax);
        }

        //------------------------------------------------------
        // Sort seeds from strongest anisotropy
        //------------------------------------------------------
        std::vector<VertexSeed> seeds;
        seeds.reserve(nv);
        for (int i = 0; i < nv; ++i)
        {
            if (anisotropy[i] > anisotropyThreshold)
            {
                seeds.push_back({ i, anisotropy[i] });
            }
        }
        std::sort(seeds.rbegin(), seeds.rend());

        //------------------------------------------------------
        // Orientation state
        //------------------------------------------------------
        std::vector<bool> visited(nv, false);

        //------------------------------------------------------
        // Multi-seed BFS
        //------------------------------------------------------
        for (const auto& seed : seeds)
        {
            const int start = seed.vertex;
            if (visited[start])
                continue;
            std::queue<int> queue;
            visited[start] = true;
            queue.push(start);
            while (!queue.empty())
            {
                int v = queue.front();
                queue.pop();
                const btm::math::dvec3& normalV = mesh.get_vertex_normal(v);
                const auto& neighbors = mesh.vertex_neighbor_vertices(v);
                for (auto nbr : neighbors)
                {
                    if (visited[nbr])
                        continue;
                    //
                    // Skip unstable vertices
                    //
                    if (anisotropy[nbr] < anisotropyThreshold)
                    {
                        continue;
                    }
                    btm::math::dvec3 transported = transport_direction(curvatures[v].kmax_dir, normalV, mesh.get_vertex_normal(nbr));
                    transported.normalize();
                    //
                    // Solve sign ambiguity
                    //
                    double score = dot(transported, curvatures[nbr].kmax_dir)+dot(transported, curvatures[nbr].kmin_dir);
                    if (score < 0.0)
                    {
                        curvatures[nbr].kmax_dir = -curvatures[nbr].kmax_dir;
                        curvatures[nbr].kmin_dir = -curvatures[nbr].kmin_dir;
                        // reproject to remove accumulated numerical drift
                        curvatures[nbr].kmax_dir = normalize(curvatures[nbr].kmax_dir - dot(curvatures[nbr].kmax_dir, normalV) * normalV);
                        curvatures[nbr].kmin_dir = normalize(curvatures[nbr].kmin_dir - dot(curvatures[nbr].kmin_dir, normalV) * normalV);
                    }
                    visited[nbr] = true;
                    queue.push(nbr);
                }
            }
        }
    }

}