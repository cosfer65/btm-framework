#pragma once

// #include <vector>
#include <algorithm>
// #include "triangle.h"
// #include "line.h"

#include "vector.h"
#include "aabb.h"
#include "triangle.h"
#include "line.h"

// Bounding Volume Hierarchy

namespace btm::spatial {
    struct BVHNode {
        btm::geometry::AABB bounds;
        int  leftChild{ -1 };
        int  rightChild{ -1 };
        int  start{ 0 };  // index into primitive array
        int  count{ 0 };  // number of primitives

        bool isLeaf() const {
            return count > 0;
        }
    };

    struct HitInfo {
        double   t{ 0.0f };
        int     triangleIndex{ -1 };
        btm::math::dpoint3  position;
        btm::math::dvec3    normal;
    };

    struct BVH {
        std::vector<BVHNode>   nodes;
        std::vector<btm::geometry::Triangle>  triangles;
    };

    namespace detail {
        inline btm::geometry::AABB triangleBounds(const btm::geometry::Triangle& tri) {
            btm::math::dpoint3 mi{
                std::min({tri.a.x(), tri.b.x(), tri.c.x()}),
                std::min({tri.a.y(), tri.b.y(), tri.c.y()}),
                std::min({tri.a.z(), tri.b.z(), tri.c.z()})
            };
            btm::math::dpoint3 ma{
                std::max({tri.a.x(), tri.b.x(), tri.c.x()}),
                std::max({tri.a.y(), tri.b.y(), tri.c.y()}),
                std::max({tri.a.z(), tri.b.z(), tri.c.z()})
            };
            return btm::geometry::AABB{ mi, ma };
        }

        inline bool intersectAABB(const btm::geometry::AABB& box, const btm::geometry::ray& _ray, double& tmin, double& tmax) {
            tmin = 0.0f;
            tmax = std::numeric_limits<double>::max();

            for (int i = 0; i < 3; ++i) {
                double origin = (i == 0 ? _ray.origin.x() : (i == 1 ? _ray.origin.y() : _ray.origin.z()));
                double dir = (i == 0 ? _ray.direction.x() : (i == 1 ? _ray.direction.y() : _ray.direction.z()));
                double minB = (i == 0 ? box.min_p.x() : (i == 1 ? box.min_p.y() : box.min_p.z()));
                double maxB = (i == 0 ? box.max_p.x() : (i == 1 ? box.max_p.y() : box.max_p.z()));

                if (dir == 0.0f) {
                    if (origin < minB || origin > maxB) return false;
                }
                else {
                    double invD = 1.0f / dir;
                    double t0 = (minB - origin) * invD;
                    double t1 = (maxB - origin) * invD;
                    if (t0 > t1) std::swap(t0, t1);
                    tmin = std::max(tmin, t0);
                    tmax = std::min(tmax, t1);
                    if (tmax < tmin) return false;
                }
            }
            return true;
        }

        // Simple ray-triangle intersection (Möller–Trumbore)
        inline bool intersectTriangle(const btm::geometry::Triangle& tri,
            const btm::geometry::ray& _ray,
            double& t,
            double& u,
            double& v)
        {
            const double EPS = 1e-6;
            btm::math::dvec3 edge1 = tri.b - tri.a;
            btm::math::dvec3 edge2 = tri.c - tri.a;
            btm::math::dvec3 pvec = btm::math::cross(_ray.direction, edge2);
            double det = btm::math::dot(edge1, pvec);

            if (std::fabs(det) < EPS) return false;
            double invDet = 1.0f / det;

            btm::math::dvec3 tvec = _ray.origin - tri.a;
            u = btm::math::dot(tvec, pvec) * invDet;
            if (u < 0.0f || u > 1.0f) return false;

            btm::math::dvec3 qvec = btm::math::cross(tvec, edge1);
            v = btm::math::dot(_ray.direction, qvec) * invDet;
            if (v < 0.0f || u + v > 1.0f) return false;

            t = btm::math::dot(edge2, qvec) * invDet;
            if (t < 0.0f) return false;

            return true;
        }

        inline int buildRecursive(BVH& bvh,
            std::vector<int>& indices,
            int start,
            int end)
        {
            int nodeIndex = static_cast<int>(bvh.nodes.size());
            bvh.nodes.emplace_back();
            BVHNode& node = bvh.nodes.back();

            // Compute bounds
            btm::geometry::AABB bounds = triangleBounds(bvh.triangles[indices[start]]);
            for (int i = start + 1; i < end; ++i) {
                bounds = merge(bounds, triangleBounds(bvh.triangles[indices[i]]));
            }
            node.bounds = bounds;

            int count = end - start;
            if (count <= 4) {
                node.start = start;
                node.count = count;
                node.leftChild = -1;
                node.rightChild = -1;
                return nodeIndex;
            }

            // Choose split axis by largest extent
            btm::math::dvec3 extents{
                bounds.max_p.x() - bounds.min_p.x(),
                bounds.max_p.y() - bounds.min_p.y(),
                bounds.max_p.z() - bounds.min_p.z()
            };
            int axis = 0;
            if (extents.y() > extents.x() && extents.y() >= extents.z()) axis = 1;
            else if (extents.z() > extents.x() && extents.z() >= extents.y()) axis = 2;

            auto centerAxis = [&](int idx) {
                const btm::geometry::Triangle& tri = bvh.triangles[idx];
                btm::math::dpoint3 c{
                    (tri.a.x() + tri.b.x() + tri.c.x()) / 3.0f,
                    (tri.a.y() + tri.b.y() + tri.c.y()) / 3.0f,
                    (tri.a.z() + tri.b.z() + tri.c.z()) / 3.0f
                };
                return (axis == 0 ? c.x() : (axis == 1 ? c.y() : c.z()));
                };

            int mid = (start + end) / 2;
            std::nth_element(indices.begin() + start,
                indices.begin() + mid,
                indices.begin() + end,
                [&](int lhs, int rhs) {
                    return centerAxis(lhs) < centerAxis(rhs);
                });

            node.leftChild = buildRecursive(bvh, indices, start, mid);
            node.rightChild = buildRecursive(bvh, indices, mid, end);
            node.start = -1;
            node.count = 0;

            return nodeIndex;
        }

    } // namespace detail

    inline BVH build(const std::vector<btm::geometry::Triangle>& tris) {
        BVH bvh;
        bvh.triangles = tris;

        if (tris.empty()) return bvh;

        std::vector<int> indices(tris.size());
        for (int i = 0; i < static_cast<int>(tris.size()); ++i) {
            indices[i] = i;
        }

        detail::buildRecursive(bvh, indices, 0, static_cast<int>(indices.size()));

        // Reorder triangles according to indices
        std::vector<btm::geometry::Triangle> reordered(tris.size());
        for (int i = 0; i < static_cast<int>(indices.size()); ++i) {
            reordered[i] = bvh.triangles[indices[i]];
        }
        bvh.triangles = std::move(reordered);

        return bvh;
    }

    inline bool intersect(const BVH& bvh,
        const btm::geometry::ray& _ray,
        HitInfo& hit)
    {
        if (bvh.nodes.empty()) return false;

        bool found = false;
        double closestT = std::numeric_limits<double>::max();
        int   closestIdx = -1;
        btm::math::dpoint3 hitPos;
        btm::math::dvec3   hitNormal;

        std::vector<int> stack;
        stack.reserve(bvh.nodes.size());
        stack.push_back(0);

        while (!stack.empty()) {
            int nodeIndex = stack.back();
            stack.pop_back();

            const BVHNode& node = bvh.nodes[nodeIndex];
            double tmin, tmax;
            if (!detail::intersectAABB(node.bounds, _ray, tmin, tmax)) {
                continue;
            }

            if (node.isLeaf()) {
                for (int i = 0; i < node.count; ++i) {
                    int triIndex = node.start + i;
                    const btm::geometry::Triangle& tri = bvh.triangles[triIndex];

                    double t, u, v;
                    if (detail::intersectTriangle(tri, _ray, t, u, v)) {
                        if (t < closestT) {
                            closestT = t;
                            closestIdx = triIndex;
                            found = true;

                            hitPos = _ray.origin + _ray.direction * t;
                            hitNormal = btm::geometry::normal(tri);
                        }
                    }
                }
            }
            else {
                if (node.leftChild >= 0) stack.push_back(node.leftChild);
                if (node.rightChild >= 0) stack.push_back(node.rightChild);
            }
        }

        if (!found) return false;

        hit.t = closestT;
        hit.triangleIndex = closestIdx;
        hit.position = hitPos;
        hit.normal = hitNormal;
        return true;
    }

    inline void refit(BVH& bvh) {
        // Simple bottom-up refit
        for (int i = static_cast<int>(bvh.nodes.size()) - 1; i >= 0; --i) {
            BVHNode& node = bvh.nodes[i];
            if (node.isLeaf()) {
                btm::geometry::AABB bounds = detail::triangleBounds(bvh.triangles[node.start]);
                for (int j = 1; j < node.count; ++j) {
                    bounds = merge(bounds, detail::triangleBounds(bvh.triangles[node.start + j]));
                }
                node.bounds = bounds;
            }
            else {
                btm::geometry::AABB bounds = bvh.nodes[node.leftChild].bounds;
                bounds = merge(bounds, bvh.nodes[node.rightChild].bounds);
                node.bounds = bounds;
            }
        }
    }

} // namespace themesh
