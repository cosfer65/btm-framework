#pragma once
#include "types.h"
#include "vector.h"
#include "aabb.h"

#include "mesh_commons.h"

#include <map>

namespace btm::mesh {
    using VertexExplicit = mesh_vertex;
    using FaceExplicit = mesh_face;

    using EdgeExplicit = mesh_edge;

    class MeshExplicit {
        std::vector<bool> visited_faces; // Flag to indicate if the face has been visited during traversal
    public:
        std::vector<VertexExplicit> vertices;
        std::vector<FaceExplicit> faces;

        // edges are stored in a map for efficient lookup by edge key
        // the edge key is a 64-bit integer that encodes the two vertex indices of the edge
        // ensuring we have a unique representation for each edge, regardless of the order of the vertices
        std::map<edge_key, EdgeExplicit> edges;
        // accessing the edges sequentially is not efficient with a map,
        // so we maintain a separate vector of edge keys for sequential access
        // this will also help us create a unified access pattern for edges, similar to vertices and faces
        // as well as serve as common interface for different types of meshes, e.g., explicit, half-edge, etc.
        std::vector<edge_key> edges_keys;

        // adjacency information for efficient traversal and neighborhood queries
        std::vector<VertexAdjacency> vertex_adjacency;     // faces incident to each vertex and neighboring vertices
        std::vector<FaceAdjacency> face_adjacency;  // faces adjacent to each face

        double m_average_edge_length = 0; // average edge length of the mesh, useful for scaling display elements like normals, curvature vectors, etc.

    public:
        MeshExplicit() = default;

        inline size_t num_vertices() const { return vertices.size(); }
        inline size_t num_faces() const { return faces.size(); }
        inline size_t num_edges() const { return edges.size(); }

        inline const std::vector<VertexExplicit>& get_vertices() const { return vertices; }
        inline const std::vector<FaceExplicit>& get_faces() const { return faces; }
        inline const std::map<edge_key, EdgeExplicit>& get_edges() const { return edges; }
        inline const btm::math::dpoint3 get_vertex_position(_UINT32 vertex_index) const { return vertices[vertex_index].position; }
        inline const btm::math::dpoint3 get_vertex_normal(_UINT32 vertex_index) const { return vertices[vertex_index].normal; }
        inline const std::vector<_UINT32>& vertex_neighbor_vertices(_UINT32 vertex_index) const { return vertex_adjacency[vertex_index].neighbor_vertices; }
        void face_neighbors(std::size_t faceIndex, std::vector<std::size_t>& neighbors) const {
            const FaceAdjacency& f = face_adjacency[faceIndex];
            for (auto neighbor : f.neighbor_faces) {
                neighbors.push_back(neighbor);
            }
        }
        btm::math::dvec3 get_face_normal(_UINT32 face_index) const {
            if (face_index >= faces.size()) {
                return btm::math::dvec3(0, 0, 0);
            }
            return faces[face_index].normal;
        }

        inline EdgeExplicit& edge(int index) {
            edge_key key = edges_keys[index];
            return edges[key];
        }
        inline const EdgeExplicit& edge(int index) const {
            edge_key key = edges_keys[index];
            return edges.at(key);
        }

        inline EdgeExplicit* find_edge(const edge_key& key) {
            auto it = edges.find(key);
            if (it == edges.end()) {
                // If the edge does not exist, create it
                return nullptr;
            }
            return &(it->second);
        }

        inline EdgeExplicit* find_edge(_UINT32 v0, _UINT32 v1) {
            edge_key key = make_edge_key(v0, v1);
            return find_edge(key);
        }

        void generate_edges();

        double compute_angle_sum(size_t vertex_index);

        void calculate_vertex_normals();

        // Compute vertex normals based on face normals and corner angles
        // area_sums and angle_sums as well
        void compute_vertex_attributes();

        void calculate_face_normals();

        void calculate_face_attributes();

        void compute_voronoi_areas();

        // Given a face and a vertex index, find the two other vertices of the face
        void opposite_vertices(const FaceExplicit& face, _UINT32 vertex_index, int& i1, int& i2) const;

        double average_edge_length() const;

        void adjacent_faces(_UINT32 face, FaceAdjacency& out_faces) const;

        void recalculateMesh();

        btm::geometry::AABB getBoundingBox();

        void translate(const btm::math::dvec3& offset);

        void flip_all_faces();

        void build_adjacency();

        void calculate_corner_angles();

        void calculate_edges_attributes();

        void build_attributes();

        // some functions to add vertices and faces are added here for
        // convenience although all the data members are public, we should still
        // provide some helper functions to maintain consistency and avoid errors
        // when adding data to the mesh. For example, when adding a face, we
        // should ensure that the vertex indices are valid and that the adjacency
        // information is updated accordingly.
        inline _UINT32 add_vertex(size_t id, const btm::math::dvec3& position) {
            vertices.push_back({ position });
            return vertices.size() - 1; // return the index of the newly added vertex
        }

        inline _UINT32 add_face(const FaceExplicit& face) {
            faces.push_back(face);
            return faces.size() - 1; // return the index of the newly added face
        }

        inline _UINT32 add_face(_UINT32 v0, _UINT32 v1, _UINT32 v2, _UINT32 base) {
            return add_face({ v0 - base, v1 - base, v2 - base });
        }

        inline _UINT32 add_face(_UINT32 v0, _UINT32 v1, _UINT32 v2, _UINT32 v3, _UINT32 base) {
            // For quads, we can split them into two triangles (v0, v1, v2) and (v0, v2, v3)
            _UINT32 f1 = add_face({ v0 - base, v1 - base, v2 - base });
            _UINT32 f2 = add_face({ v0 - base, v2 - base, v3 - base });
            return f1; // return the index of the first triangle face
        }

        inline const FaceExplicit& get_face(_UINT32 index) const {
            return faces[index];
        }

        inline const VertexExplicit& get_vertex(_UINT32 index) const {
            return vertices[index];
        }

        void clear_faces_status();

        void orient();
        double component_signed_volume();
    };

    class IMeshExplicit : public IMeshSource {
        MeshExplicit* m_mesh;
    public:
        IMeshExplicit(MeshExplicit* m) :m_mesh(m) {}
        virtual ~IMeshExplicit() {}

        virtual size_t num_vertices() const { return m_mesh->num_vertices(); }
        virtual size_t num_faces() const { return m_mesh->num_faces(); }
        virtual size_t num_edges() const { return m_mesh->num_edges(); }

        virtual int* edge_incident_faces(_UINT32 edge_index) const { return m_mesh->edge(edge_index).incident_faces; }
        virtual int* edge_incident_faces(index_t origin, index_t target) const { return m_mesh->edges[make_edge_key(origin, target)].incident_faces; }
        virtual mesh_edge* edge(_UINT32 edge_index) const { return &(m_mesh->edge(edge_index)); }

        virtual const btm::math::dpoint3 get_vertex_position(_UINT32 vertex_index) const { return m_mesh->get_vertex_position(vertex_index); }
        virtual const btm::math::dpoint3 get_vertex_normal(_UINT32 vertex_index) const { return m_mesh->get_vertex_normal(vertex_index); }
        virtual const std::vector<_UINT32>& vertex_neighbor_vertices(_UINT32 vertex_index) const { return m_mesh->vertex_neighbor_vertices(vertex_index); }

        virtual mesh_vertex* vertex(size_t index) const { return &(m_mesh->vertices[index]); }
        virtual mesh_face* face(size_t index) const { return &(m_mesh->faces[index]); }
        virtual std::vector<_UINT32>& vertex_incident_faces(_UINT32 vertex_index) const { return m_mesh->vertex_adjacency[vertex_index].incident_faces; }
        virtual std::vector<_UINT32>& vertex_incident_vertices(_UINT32 vertex_index) const { return m_mesh->vertex_adjacency[vertex_index].neighbor_vertices; }
        virtual VertexAdjacency& vertex_adjacency(_UINT32 vertex_index) const { return m_mesh->vertex_adjacency[vertex_index]; }

        virtual void face_neighbors(std::size_t faceIndex, std::vector<std::size_t>& neighbors) const { return m_mesh->face_neighbors(faceIndex, neighbors); }
        virtual const btm::math::dpoint3 get_face_normal(_UINT32 face_index) const { return m_mesh->get_face_normal(face_index); }
    };
} // namespace btm
