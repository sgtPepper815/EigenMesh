#include <Eigen/Sparse>
#include <random>

#include "mesh_processing.h"
#include "../spectral/mesh_operators.h"

Mesh MeshProcessing::laplacian_smoothing(const Mesh& mesh, double tau)
{
	Eigen::MatrixXd V = mesh.vertices();
	Eigen::MatrixXi F = mesh.faces();

	Eigen::SparseMatrix L = MeshOperators::graph_laplacian(mesh);

	Eigen::MatrixXd V_new = V - tau * L * V;

	return Mesh(V_new, F);
}

Mesh MeshProcessing::add_noise(const Mesh& mesh, double amplitude)
{
	Eigen::MatrixXd V = mesh.vertices();
	Eigen::MatrixXi F = mesh.faces();

	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_real_distribution<double> dist(-amplitude, amplitude);

	for (int i = 0; i < mesh.vertex_count(); i++)
	{
		double epsilon = dist(gen);

		V.row(i) = V.row(i) * (1 + epsilon);
	}


	return Mesh(V, F);
}
