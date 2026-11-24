#pragma once
#include "types.h"
#include "vector.h"

namespace btm::mesh {
    struct EdgeKey {
        index_t a, b;
        bool operator==(const EdgeKey& o) const { return a == o.a && b == o.b; }
    };

    struct EdgeKeyHash {
        std::size_t operator()(const EdgeKey& k) const {
            return (std::size_t(k.a) << 32) ^ std::size_t(k.b);
        }
    };


    struct he_vertex {
        index_t halfedge = invalid;   // one outgoing half-edge (origin at this vertex)
    };

    struct he_face {
        index_t halfedge = invalid;   // one half-edge on the face cycle
    };

    struct he_edge {
        index_t target = invalid;     // vertex this half-edge points TO
        index_t origin = invalid;     // vertex this half-edge originates FROM
        index_t twin = invalid;     // opposite half-edge
        index_t next = invalid;     // next half-edge in face cycle
        index_t face = invalid;     // face this half-edge belongs to
    };

    // faces & vertices adjacent to the vertex
    struct VertexAdjacency {
        std::vector<_UINT32> incident_faces;     // Faces that share this vertex
        std::vector<_UINT32> neighbor_vertices;  // Vertices that are neighbors of this vertex
    };

    // faces adjacent to the face
    struct FaceAdjacency {
        std::vector<_UINT32> neighbor_faces;  // Faces that share an edge with this face
        inline void clear() {
            neighbor_faces.clear();
            neighbor_faces.reserve(3); // A triangle face can have at most 3 neighboring faces
        }
        inline void add_neighbor_face(_UINT32 face_id) {
            if (neighbor_faces.size() < 3) {
                neighbor_faces.push_back(face_id);
            }
        }
    };

    // vertex data
    struct mesh_vertex {
        btm::math::dpoint3 position;
        btm::math::dvec3 normal; // Normal at the vertex
        double voronoi_area; // Voronoi area associated with the vertex
        double area_sum; // Sum of areas of incident faces for the vertex
        double angle_sum; // Sum of corner angles at the vertex
        bool is_boundary; // Flag indicating if the vertex is on the boundary
    };

    // face data
    struct mesh_face {
        _UINT32 v0, v1, v2;  // vertex indices of the triangle face
        btm::math::dvec3 normal; // Normal of the face
        btm::math::dpoint3 center; // Center of the face
        double angles[3]; // corner angles at v0, v1, v2
        double area; // Area of the face
        bool visited = false; // Flag for traversal algorithms

        // index of a vertex in the face
        inline _UINT32 v(int index) const {
            switch (index) {
            case 0: return v0;
            case 1: return v1;
            case 2: return v2;
            default: 
#ifdef _DEBUG
                throw std::out_of_range("FaceExplicit::v index out of range");
#else
                return invalid;
#endif
            }
        }

        // angle at a vertex in the face
        inline double angle(int vertex_id) const {
            if (vertex_id == v0) return angles[0];
            if (vertex_id == v1) return angles[1];
            if (vertex_id == v2) return angles[2];
#ifdef _DEBUG
            throw std::out_of_range("FaceExplicit::angle vertex_id out of range");
#else
            return 0;
#endif
        }

        // flip the face orientation by swapping v1 and v2
        inline void flip() {
            std::swap(v1, v2);
            std::swap(angles[1], angles[2]);
            normal = -normal;
        }

        // translate the face by a given offset
        inline void translate(const btm::math::dvec3& translation) {
            center += translation;
        }
    };

    // edge data
    struct mesh_edge {
        edge_key key;  // Unique key for the edge
        mesh_edge(_UINT32 v0 = 0, _UINT32 v1 = 0) : key(make_edge_key(v0, v1)) {}
        inline _UINT32 v0() const {
            return key >> 32; // desc.v0;
        }
        inline _UINT32 v1() const {
            return key & 0xFFFFFFFF; // desc.v1;
        }

        // each edge can be incident to at most two faces in a triangle mesh, so we can store the incident face indices in a fixed-size array
        int incident_faces[2] = { -1, -1 };       // Store up to two incident faces for a triangle edge
        int incident_faces_size = 0;              // Number of incident faces currently stored
        inline int f0() const {
            return incident_faces[0];
        }
        inline int f1() const {
            return incident_faces[1];
        }
        inline bool is_boundary() const {         // An edge is a boundary edge if it is incident to only one face
            return incident_faces_size < 2;
        }
        inline void add_incident_face(_UINT32 face_id) {
            if (face_id < 0) return; // invalid face id
            if (incident_faces_size == 0) {
                incident_faces[incident_faces_size++] = face_id;
            }
            else if (incident_faces_size == 1) {
                if (incident_faces[0] != face_id)
                    incident_faces[incident_faces_size++] = face_id;
            }
        }
    };

    // base adapter class for MeshExplicit and MeshHalfEdge
    class IMeshSource {
    public:
        IMeshSource() {}
        virtual ~IMeshSource() {}

        virtual size_t num_vertices() const = 0;
        virtual size_t num_faces() const = 0;
        virtual size_t num_edges() const = 0;

        virtual int* edge_incident_faces(_UINT32 edge_index) const = 0;
        virtual int* edge_incident_faces(index_t origin, index_t target) const = 0;
        virtual mesh_edge* edge(_UINT32 edge_index) const = 0;
        
        virtual const btm::math::dpoint3 get_vertex_position(_UINT32 vertex_index) const = 0;
        virtual const btm::math::dpoint3 get_vertex_normal(_UINT32 vertex_index) const = 0;
        virtual const std::vector<_UINT32>& vertex_neighbor_vertices(_UINT32 vertex_index) const = 0;

        virtual mesh_vertex* vertex(size_t index) const = 0;
        virtual mesh_face* face(size_t index) const = 0;
        virtual std::vector<_UINT32>& vertex_incident_faces(_UINT32 vertex_index) const = 0;
        virtual std::vector<_UINT32>& vertex_incident_vertices(_UINT32 vertex_index) const = 0;
        virtual VertexAdjacency& vertex_adjacency(_UINT32 vertex_index) const = 0;

        virtual void face_neighbors(std::size_t faceIndex, std::vector<std::size_t>& neighbors) const = 0;

        ///////
        virtual const btm::math::dpoint3 get_face_normal(_UINT32 face_index) const = 0;

    };
}