#include "mesh_operators.h"

Eigen::SparseMatrix<double> MeshOperators::adjacency_matrix(const Mesh& mesh)
{
	Eigen::Index n = mesh.vertex_count();
	Eigen::SparseMatrix<double> A = Eigen::SparseMatrix<double>(n, n);

	const Eigen::MatrixXi& F = mesh.faces();

	for (Eigen::Index i = 0; i < F.rows(); i++)
	{
		int a = F(i, 0);
		int b = F(i, 1);
		int c = F(i, 2);

		A.coeffRef(a, b) = 1;
		A.coeffRef(b, a) = 1;

		A.coeffRef(b, c) = 1;
		A.coeffRef(c, b) = 1;

		A.coeffRef(c, a) = 1;
		A.coeffRef(a, c) = 1;
	}

	A.makeCompressed();

	return A;
}

Eigen::SparseMatrix<double> MeshOperators::degree_matrix(const Eigen::SparseMatrix<double>& A)
{
	Eigen::Index n = A.rows();
	Eigen::SparseMatrix<double> D = Eigen::SparseMatrix<double>(n, n);

	for (Eigen::Index i = 0; i < n; i++)
	{
		double degree = 0;

		for (Eigen::Index j = 0; j < n; j++)
		{
			degree = degree + A.coeff(i, j);
		}

		D.coeffRef(i, i) = degree;
	}

	return D;
}

Eigen::SparseMatrix<double> MeshOperators::graph_laplacian(const Mesh& mesh)
{
	Eigen::SparseMatrix<double> A = adjacency_matrix(mesh);
	Eigen::SparseMatrix<double> D = degree_matrix(A);

	Eigen::SparseMatrix<double> L = D - A;

	return L;
}
