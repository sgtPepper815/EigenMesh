#pragma once
#include <QOpenGLWidget>
#include <QOpenGLFunctions_4_1_Core>
#include <qmatrix4x4.h>

#include "geometry/mesh.h"

class Viewport : public QOpenGLWidget, protected QOpenGLFunctions_4_1_Core
{
public:
    explicit Viewport(QWidget* parent = nullptr);
    ~Viewport() override;

    void apply_smoothing(double tau);

protected:
    void initializeGL() override;
    void paintGL() override;
    void resizeGL(int width, int height) override;

private:
    GLuint m_vao = 0;
    GLuint m_vbo = 0;
    GLuint m_ebo = 0;
    GLuint m_program = 0;
    GLint m_mvp_location = -1;
    QMatrix4x4 m_projection;

    Mesh m_original_mesh;
    Mesh m_mesh;
    GLsizei m_index_count = 0;
    void upload_mesh();

    GLint m_model_location = -1;

};