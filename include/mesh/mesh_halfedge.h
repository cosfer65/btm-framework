#pragma once

#include <vector>
#include <unordered_map>
#include <unordered_set>

#include  "types.h"

#include "vector.h"

#include  "mesh_commons.h"

namespace btm::mesh {
    class MeshExplicit;

    struct EdgeKey {
        index_t a, b;
        bool operator==(const EdgeKey& o) const { return a == o.a && b == o.b; }
    };

    struct EdgeKeyHash {
        std::size_t operator()(const EdgeKey& k) const {
            return (std::size_t(k.a) << 32) ^ std::size_t(k.b);
        }
    };

    struct MeshHalfEdge {
        // mesh topology
        std::vector<he_vertex>   vertices;
        std::vector<he_face>     faces;
        std::vector<he_edge>     halfedges;

        std::unordered_map<EdgeKey, index_t, EdgeKeyHash> halfedge_map;

        // mesh geometry
        std::vector<mesh_vertex> e_vertices;
        std::vector<mesh_face>  e_faces;

        // mesh adjacency
        std::vector<VertexAdjacency> vertex_adjacency;     // faces incident to each vertex and neighboring vertices
        std::vector<FaceAdjacency> face_adjacency;  // faces adjacent to each face

        size_t num_vertices() const { return vertices.size(); }
        size_t num_faces() const { return faces.size(); }

        inline btm::math::dvec3 vertex_position(index_t index) const {
            if (e_vertices.size() <= index)
                return btm::math::dvec3(0, 0, 0);
            return e_vertices[index].position;
        }
        inline btm::math::dvec3 vertex_normal(index_t index) const {
            if (e_vertices.size() <= index)
                return btm::math::dvec3(0, 0, 0);
            return e_vertices[index].normal;
        }

        inline const std::vector<_UINT32>& vertex_neighbor_vertices(_UINT32 vertex_index) const { return vertex_adjacency[vertex_index].neighbor_vertices; }

        void clear() {
            vertices.clear();
            faces.clear();
            halfedges.clear();
            halfedge_map.clear();

            e_vertices.clear();
            e_faces.clear();
            vertex_adjacency.clear();
            face_adjacency.clear();
        }

        index_t add_vertices(index_t many) {
            index_t start = static_cast<index_t>(vertices.size());
            vertices.resize(start + many);
            return start;
        }

        index_t add_vertex() {
            vertices.emplace_back();
            // e_vertices.push_back(mesh_vertex{ btm::math::dvec3(0.0, 0.0, 0.0), btm::math::dvec3(0.0, 0.0, 0.0), 0.0, 0.0, 0.0, false });
            return static_cast<index_t>(vertices.size() - 1);
        }

        _UINT32 add_vertex(size_t id, const btm::math::dvec3& position) {
            e_vertices.push_back(mesh_vertex{ position, btm::math::dvec3(0.0, 0.0, 0.0), 0.0, 0.0, 0.0, false });
            return add_vertex();
        }

        index_t add_face() {
            faces.emplace_back();
            // e_faces.push_back(mesh_face{ 0, 0, 0 });
            return static_cast<index_t>(faces.size() - 1);
        }

        _UINT32 add_face(_UINT32 v0, _UINT32 v1, _UINT32 v2, _UINT32 base) {
            e_faces.push_back(mesh_face{ v0, v1, v2 });
            return add_face();
        }

        _UINT32 add_face(_UINT32 v0, _UINT32 v1, _UINT32 v2, _UINT32 v3, _UINT32 base) {
            // For quads, we can split them into two triangles (v0, v1, v2) and (v0, v2, v3)
            add_face(v0, v1, v2, base);
            return add_face(v0, v2, v3, base);
        }

        index_t add_halfedge(index_t origin, index_t target) {
            halfedges.emplace_back();
            halfedges.back().origin = origin;
            halfedges.back().target = target;
            index_t h = static_cast<index_t>(halfedges.size() - 1);
            halfedge_map[{origin, target}] = h;
            return h;
        }

        index_t findEdge(index_t origin, index_t target) const {
            auto it = halfedge_map.find({origin, target});
            if (it != halfedge_map.end()) {
                return it->second;
            }
            return invalid;
        }

        bool is_valid(index_t h) const {
            return h != invalid && h < halfedges.size();
        }

        bool is_boundary(index_t h) const {
            return !is_valid(halfedges[h].face);
        }

        index_t twin(index_t h) const { return halfedges[h].twin; }
        index_t next(index_t h) const { return halfedges[h].next; }
        index_t to_vertex(index_t h) const { return halfedges[h].target; }
        index_t face_of(index_t h) const { return halfedges[h].face; }
        index_t opposite_face_of(index_t h) const { 
            index_t o = halfedges[h].twin;
            if (o != invalid) {
                return halfedges[o].face;
            }
            return invalid;
        }

        void face_neighbors(index_t face_id, std::vector<std::size_t>& neighbors) const {
            neighbors.clear();
            for_each_halfedge_in_face(face_id, [&](index_t h) {
                index_t twin_h = halfedges[h].twin;
                if (is_valid(twin_h)) {
                    index_t neighbor_face = halfedges[twin_h].face;
                    if (is_valid(neighbor_face)) {
                        neighbors.push_back(neighbor_face);
                    }
                }
                });
        }

        // ------------------------------------------------------------
        // he_face cycle iteration
        // ------------------------------------------------------------
        template <typename Func>
        void for_each_halfedge_in_face(index_t face_id, Func func) const {
            index_t h0 = faces[face_id].halfedge;
            index_t h = h0;
            do {
                func(h);
                h = halfedges[h].next;
            } while (h != h0);
        }

        // ------------------------------------------------------------
        // he_vertex outgoing half-edges (around vertex)
        // ------------------------------------------------------------
        template <typename Func>
        void for_each_outgoing_halfedge(index_t v, Func func) const {
            index_t h0 = vertices[v].halfedge;
            if (!is_valid(h0)) return;

            index_t h = h0;
            do {
                func(h);
                index_t ht = halfedges[h].twin;
                if (!is_valid(ht)) break; // safety on broken topology
                h = halfedges[ht].next;
            } while (h != h0 && is_valid(h));
        }

        // ------------------------------------------------------------
        // he_vertex neighbors (1-ring)
        // ------------------------------------------------------------
        template <typename Func>
        void for_each_vertex_neighbor(index_t v, Func func) const {
            index_t h0 = vertices[v].halfedge;
            if (!is_valid(h0)) return;

            index_t h = h0;
            do {
                func(halfedges[h].target); // TO vertex of outgoing half-edge
                index_t ht = halfedges[h].twin;
                if (!is_valid(ht)) break;
                h = halfedges[ht].next;
            } while (h != h0 && is_valid(h));
        }

        // ------------------------------------------------------------
        // Faces incident to vertex
        // ------------------------------------------------------------
        template <typename Func>
        void for_each_face_incident(index_t v, Func func) const {
            index_t h0 = vertices[v].halfedge;
            if (!is_valid(h0)) return;

            index_t h = h0;
            do {
                index_t f = halfedges[h].face;
                if (f != invalid)
                    func(f);

                index_t ht = halfedges[h].twin;
                if (!is_valid(ht)) break;
                h = halfedges[ht].next;
            } while (h != h0 && is_valid(h));
        }

        // ------------------------------------------------------------
        // Iterate unique edges
        // ------------------------------------------------------------
        template <typename Func>
        void for_each_edge(Func func) const {
            for (index_t h = 0; h < halfedges.size(); ++h) {
                index_t t = halfedges[h].twin;
                func(h, t);
            }
        }

        // ------------------------------------------------------------
        // Edge helpers
        // ------------------------------------------------------------
        index_t edge_to(index_t h) const {
            return halfedges[h].target;
        }

        index_t edge_from(index_t h) const {
            index_t prev = invalid;
            // prev in face cycle: find half-edge whose next == h
            for (index_t i = 0; i < halfedges.size(); ++i) {
                if (halfedges[i].next == h) {
                    prev = i;
                    break;
                }
            }
            return is_valid(prev) ? halfedges[prev].target : invalid;
        }

        index_t edge_left_face(index_t h) const {
            return halfedges[h].face;
        }

        index_t edge_right_face(index_t h) const {
            index_t ht = halfedges[h].twin;
            return is_valid(ht) ? halfedges[ht].face : invalid;
        }

        // ------------------------------------------------------------
        // Build half-edge mesh from explicit mesh
        // ------------------------------------------------------------
        void build_from_explicit(MeshExplicit& mesh);

        // ------------------------------------------------------------
        // Build half-edge mesh from triangle list
        // ------------------------------------------------------------
        void build(int num_vertices, const std::vector<std::tuple<int, int, int>>& tris);

        // ------------------------------------------------------------
        // Create boundary half-edges for edges without twins
        // ------------------------------------------------------------
        void build_boundary_halfedges();

        // ------------------------------------------------------------
        // Robust boundary cycle builder
        // ------------------------------------------------------------
        void build_boundary_cycles();

        // ------------------------------------------------------------
        // Validation
        // ------------------------------------------------------------
        bool validate() const;

        void face_neighbors(std::size_t faceIndex, std::vector<std::size_t>& neighbors) const {
            index_t h0 = faces[faceIndex].halfedge;
            index_t h = h0;
            do {
                // collect incident faces of the half-edge's twin
                auto t = halfedges[h].twin;
                if (is_valid(t)) {
                    index_t neighbor_face = halfedges[t].face;
                    if (is_valid(neighbor_face) && neighbor_face != faceIndex) {
                        neighbors.push_back(neighbor_face);
                    }
                }
                h = halfedges[h].next;
            } while (h != h0);

        }
        btm::math::dvec3 get_face_normal(_UINT32 face_index) const {
            if (face_index >= e_faces.size()) {
                return btm::math::dvec3(0, 0, 0);
            }
            return e_faces[face_index].normal;
        }
    };


    class IMeshHalfEdge : public IMeshSource {
        MeshHalfEdge* m_mesh;
    public:
        IMeshHalfEdge(MeshHalfEdge* m) :m_mesh(m) {}
        virtual ~IMeshHalfEdge() {}

        virtual size_t num_vertices() const { return m_mesh->num_vertices(); }
        virtual size_t num_faces() const { return m_mesh->num_faces(); }
        virtual size_t num_edges() const { return 0; /*m_mesh->num_edges();*/ }

        virtual int* edge_incident_faces(_UINT32 edge_index) const { return nullptr; }
        virtual int* edge_incident_faces(index_t origin, index_t target) const { return nullptr; }
        virtual mesh_edge* edge(_UINT32 edge_index) const { return nullptr; }

        virtual const btm::math::dpoint3 get_vertex_position(_UINT32 vertex_index) const { return m_mesh->vertex_position(vertex_index); }
        virtual const btm::math::dpoint3 get_vertex_normal(_UINT32 vertex_index) const { return m_mesh->vertex_normal(vertex_index); }
        virtual const std::vector<_UINT32>& vertex_neighbor_vertices(_UINT32 vertex_index) const { return m_mesh->vertex_neighbor_vertices(vertex_index); }

        virtual mesh_vertex* vertex(size_t index) const { return &(m_mesh->e_vertices[index]); }
        virtual mesh_face* face(size_t index) const { return &(m_mesh->e_faces[index]); }
        virtual std::vector<_UINT32>& vertex_incident_faces(_UINT32 vertex_index) const { return m_mesh->vertex_adjacency[vertex_index].incident_faces; }
        virtual std::vector<_UINT32>& vertex_incident_vertices(_UINT32 vertex_index) const { return m_mesh->vertex_adjacency[vertex_index].neighbor_vertices; }
        virtual VertexAdjacency& vertex_adjacency(_UINT32 vertex_index) const { return m_mesh->vertex_adjacency[vertex_index]; }

        virtual void face_neighbors(std::size_t faceIndex, std::vector<std::size_t>& neighbors) const { return m_mesh->face_neighbors(faceIndex, neighbors); }
        virtual const btm::math::dpoint3 get_face_normal(_UINT32 face_index) const { return m_mesh->get_face_normal(face_index); }
    };
} // namespace btm
