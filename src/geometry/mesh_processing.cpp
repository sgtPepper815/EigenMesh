#include <Eigen/Sparse>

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
