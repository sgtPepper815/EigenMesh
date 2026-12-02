#pragma once
#include <Eigen/Dense>

class Mesh
{
public:
	Mesh() = default;

	Mesh(const Eigen::MatrixXd& vertices, const Eigen::MatrixXi& faces);

	const Eigen::MatrixXd& vertices() const { return m_vertices; }
	const Eigen::MatrixXi& faces() const { return m_faces; };

	Eigen::Index vertex_count() const { return m_vertices.rows(); }
	Eigen::Index face_count() const { return m_faces.rows(); }

private:
	Eigen::MatrixXd m_vertices;
	Eigen::MatrixXi m_faces;;
};