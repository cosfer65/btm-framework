#pragma once

#include <vector>
#include "vector.h"

namespace btm::geometry
{
    //----------------------
    // Core data structures
    //----------------------

    struct SurfacePoint
    {
        btm::math::dpoint3 x; // position
        btm::math::dvec3 xu;  // ∂x/∂u
        btm::math::dvec3 xv;  // ∂x/∂v
        btm::math::dvec3 n;   // unit normal
    };

    struct MetricTensor
    {
        double E, F, G;
    };

    struct Curvatures
    {
        double H; // mean curvature
        double K; // Gaussian curvature
    };

    struct CurvatureTensor
    {
        double k1, k2;
        btm::math::dvec3 d1, d2; // principal directions
    };

    inline CurvatureTensor computeCurvature(
        const SurfacePoint& p,
        const btm::math::dvec3& xuu,
        const btm::math::dvec3& xuv,
        const btm::math::dvec3& xvv)
    {
        // Build first and second fundamental forms
        double E = dot(p.xu, p.xu);
        double F = dot(p.xu, p.xv);
        double G = dot(p.xv, p.xv);

        double L = dot(xuu, p.n);
        double M = dot(xuv, p.n);
        double N = dot(xvv, p.n);
        // Solve generalized eigenproblem |II - k I| = 0
        // (implementation omitted for brevity)

        CurvatureTensor K;
        // fill K.k1, K.k2, K.d1, K.d2
        return K;
    }

    struct TangentFrame
    {
        btm::math::dvec3 t1, t2, n;
    };

    //----------------------
    // Parametric surfaces
    //----------------------
    inline MetricTensor computeMetric(const SurfacePoint& p)
    {
        MetricTensor m;
        m.E = dot(p.xu, p.xu);
        m.F = dot(p.xu, p.xv);
        m.G = dot(p.xv, p.xv);
        return m;
    }

    inline btm::math::dvec3 computeNormal(const SurfacePoint& p)
    {
        return normalize(cross(p.xu, p.xv));
    }

    inline Curvatures computeHK(
        const SurfacePoint& p,
        const btm::math::dvec3& xuu,
        const btm::math::dvec3& xuv,
        const btm::math::dvec3& xvv)
    {
        MetricTensor m = computeMetric(p);

        double L = dot(xuu, p.n);
        double M = dot(xuv, p.n);
        double N = dot(xvv, p.n);

        double denom = (m.E * m.G - m.F * m.F);

        Curvatures c;
        c.H = (m.G * L - 2.0 * m.F * M + m.E * N) / (2.0 * denom);
        c.K = (L * N - M * M) / denom;
        return c;
    }

    // inline btm::math::basematrix<double, 2, 2> shapeOperator(
    //     const SurfacePoint& p,
    //     const btm::math::dvec3& xuu,
    //     const btm::math::dvec3& xuv,
    //     const btm::math::dvec3& xvv)
    // {
    //     MetricTensor m = computeMetric(p);
    // 
    //     double L = dot(xuu, p.n);
    //     double M = dot(xuv, p.n);
    //     double N = dot(xvv, p.n);
    // 
    //     // fmat2 I  = { {m.E, m.F}, {m.F, m.G} };
    //     // fmat2 II = { {L,   M  }, {M,   N  } };
    //     btm::math::basematrix<double, 2, 2> I({ m.E, m.F, m.F, m.G });
    //     btm::math::basematrix<double, 2, 2> II({ L, M, M, N });
    // 
    //     return btm::math::inverse(I) * II;
    // }

    inline TangentFrame buildFrame(const SurfacePoint& p)
    {
        TangentFrame f;
        f.t1 = normalize(p.xu);
        f.n = normalize(cross(p.xu, p.xv));
        f.t2 = normalize(cross(f.n, f.t1));
        return f;
    }

    //----------------------
    // Discrete mesh hooks
    //----------------------

    struct Mesh
    {
        // You’ll wire these to your actual mesh type.
        int vertexCount() const;

        btm::math::dpoint3 position(int v) const;
        void setPosition(int v, const btm::math::dpoint3& p);

        std::vector<int> facesAroundVertex(int v) const;
        std::vector<int> edgesAroundVertex(int v) const;
        std::vector<int> facesAroundEdge(int v0, int v1) const;

        btm::math::dvec3 faceNormal(int f) const;
        double faceArea(int f) const;
        double cornerAngle(int f, int v) const;

        int thirdVertexOfFace(int f, int v0, int v1) const;
        int otherVertex(int e, int v) const;
    };

    inline btm::math::dvec3 computeVertexNormal(int v, const Mesh& mesh)
    {
        btm::math::dvec3 n(0.0);
        for (auto f : mesh.facesAroundVertex(v))
        {
            btm::math::dvec3 fn = mesh.faceNormal(f);
            double angle = mesh.cornerAngle(f, v);
            n += angle * fn;
        }
        return btm::math::normalize(n);
    }

    inline btm::math::dvec3 vertexNormalAngleWeighted(int v, const Mesh& mesh)
    {
        btm::math::dvec3 n(0.0f);
        for (auto f : mesh.facesAroundVertex(v))
        {
            btm::math::dvec3 fn = mesh.faceNormal(f);
            double angle = mesh.cornerAngle(f, v);
            n += angle * fn;
        }
        return btm::math::normalize(n);
    }

    inline btm::math::dvec3 meanCurvatureNormal(int v, const Mesh& mesh)
    {
        btm::math::dvec3 sum(0.0f);
        double area = 0.0;

        for (auto f : mesh.facesAroundVertex(v))
        {
            double A = mesh.faceArea(f);
            area += A;
            btm::math::dvec3 n = mesh.faceNormal(f);
            sum += A * n;
        }

        return sum / (2.0 * area);
    }

    inline double cotangentWeight(const Mesh& mesh, int v0, int v1)
    {
        auto faces = mesh.facesAroundEdge(v0, v1);
        double w = 0.0;

        for (auto f : faces)
        {
            int v2 = mesh.thirdVertexOfFace(f, v0, v1);

            btm::math::dvec3 a = mesh.position(v0) - mesh.position(v2);
            btm::math::dvec3 b = mesh.position(v1) - mesh.position(v2);

            double cosA = btm::math::dot(a, b);
            double sinA = btm::math::length<double>(btm::math::cross(a, b));

            w += cosA / sinA;
        }

        return 0.5 * w;
    }

    inline btm::math::dvec3 laplacian(int v, const Mesh& mesh)
    {
        btm::math::dvec3 sum(0.0f);
        double wsum = 0.0;

        for (auto e : mesh.edgesAroundVertex(v))
        {
            int j = mesh.otherVertex(e, v);
            double w = cotangentWeight(mesh, v, j);
            sum += w * (mesh.position(j) - mesh.position(v));
            wsum += w;
        }

        return (wsum > 0.0) ? sum / wsum : btm::math::dvec3(0.0f);
    }

    inline void smoothMesh(Mesh& mesh, double timestep)
    {
        std::vector<btm::math::dvec3> newPos(mesh.vertexCount());

        for (int v = 0; v < mesh.vertexCount(); ++v)
        {
            btm::math::dvec3 lap = laplacian(v, mesh);
            newPos[v] = mesh.position(v) + timestep * lap;
        }

        for (int v = 0; v < mesh.vertexCount(); ++v)
            mesh.setPosition(v, newPos[v]);
    }

    inline double refinementMetric(const Curvatures& c, double targetSize)
    {
        double k = std::max(std::abs(c.H), std::abs(c.K));
        return targetSize / (1.0 + targetSize * k);
    }
} // namespace btm:;geometry
