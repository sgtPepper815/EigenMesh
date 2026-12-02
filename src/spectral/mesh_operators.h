#pragma once
#include <Eigen/Sparse>

#include "../geometry/mesh.h"

class MeshOperators
{
public:
	static Eigen::SparseMatrix<double> adjacency_matrix(const Mesh& mesh);
	static Eigen::SparseMatrix<double> degree_matrix(const Eigen::SparseMatrix<double>& A);
	static Eigen::SparseMatrix<double> graph_laplacian(const Mesh& mesh);
private:

};