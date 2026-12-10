#include "mesh_creator.h"

#include <cmath>
#include <numbers>
#include <stdexcept>
#include <cassert>

Mesh MeshCreator::create_cube()
{
	Eigen::MatrixXd V(8, 3);

    V << -0.5f, -0.5f, 0.5f, // 0
        0.5f, -0.5f, 0.5f, // 1
        0.5f, 0.5f, 0.5f, // 2
        -0.5f, 0.5f, 0.5f, // 3

        -0.5f, -0.5f, -0.5f, // 4
        0.5f, -0.5f, -0.5f, // 5
        0.5f, 0.5f, -0.5f, // 6
        -0.5f, 0.5f, -0.5f;  // 7

	Eigen::MatrixXi F(12, 3);

    F << 0, 1, 2,
        2, 3, 0, // Front
        5, 4, 7,
        7, 6, 5, // Back
        4, 0, 3,
        3, 7, 4, // Left
        1, 5, 6,
        6, 2, 1, // Right
        3, 2, 6,
        6, 7, 3, // Top
        4, 5, 1,
        1, 0, 4;  // Bottom


	return Mesh(V, F);
}

Mesh MeshCreator::create_sphere(
    double radius,
    int stacks,
    int slices)
{
    if (radius <= 0.0 || stacks < 2 || slices < 3)
    {
        throw std::invalid_argument("Invalid sphere parameters");
    }

    const int vertex_count = 2 + (stacks - 1) * slices;
    const int face_count = 2 * (stacks - 1) * slices;

    Eigen::MatrixXd V(vertex_count, 3);
    Eigen::MatrixXi F(face_count, 3);

    constexpr double pi = std::numbers::pi_v<double>;

    int vertex_index = 0;
    int face_index = 0;

    // ========================================
    // Vertices
    // ========================================

    // North pole
    V.row(vertex_index++) << 0.0, 0.0, radius;

    // Inner rings
    for (int i = 1; i < stacks; ++i)
    {
        double theta = pi * i / stacks;

        for (int j = 0; j < slices; ++j)
        {
            double phi = 2.0 * pi * j / slices;

            double x = radius * std::sin(theta) * std::cos(phi);
            double y = radius * std::sin(theta) * std::sin(phi);
            double z = radius * std::cos(theta);

            V.row(vertex_index++) << x, y, z;
        }
    }

    // South pole
    V.row(vertex_index++) << 0.0, 0.0, -radius;

    // ========================================
    // Faces
    // ========================================

    // North pole
    for (int j = 0; j < slices; ++j)
    {
        int current = 1 + j;
        int next = 1 + (j + 1) % slices;

        F.row(face_index++) << 0, current, next;
    }

    // Connect inner rings
    for (int i = 0; i < stacks - 2; ++i)
    {
        for (int j = 0; j < slices; ++j)
        {
            int next = (j + 1) % slices;

            int a = 1 + i * slices + j;
            int b = 1 + i * slices + next;

            int c = 1 + (i + 1) * slices + j;
            int d = 1 + (i + 1) * slices + next;

            F.row(face_index++) << a, c, b;
            F.row(face_index++) << b, c, d;
        }
    }

    // South pole
    const int south_pole = vertex_count - 1;
    const int last_ring = 1 + (stacks - 2) * slices;

    for (int j = 0; j < slices; ++j)
    {
        int current = last_ring + j;
        int next = last_ring + (j + 1) % slices;

        F.row(face_index++) << south_pole, next, current;
    }

    // ========================================
    // Validation
    // ========================================

    assert(vertex_index == V.rows());
    assert(face_index == F.rows());

    assert(F.minCoeff() >= 0);
    assert(F.maxCoeff() < vertex_count);

    return Mesh(V, F);
}
