#include "mesh.h"

Mesh::Mesh(const Eigen::MatrixXd& vertices, const Eigen::MatrixXi& faces)
	: m_vertices(vertices), m_faces(faces)
{
}
