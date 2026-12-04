#include "viewport.h"
#include "geometry/mesh_creator.h"
#include "geometry/mesh_processing.h"
#include "spectral/mesh_operators.h"

namespace
{
    constexpr auto vertexSource = R"(
        #version 410 core

        layout(location = 0) in vec3 aPosition;

        uniform mat4 mvp_matrix;
        uniform mat4 model_matrix;

        out vec3 v_world_position;

        void main()
        {
            v_world_position = vec3(model_matrix * vec4(aPosition, 1.0));

            gl_Position = mvp_matrix * vec4(aPosition, 1.0);
        }
    )";

    constexpr auto fragmentSource = R"(
        #version 410 core

        in vec3 v_world_position;

        out vec4 FragColor;

        void main()
        {
            vec3 dx = dFdx(v_world_position);
            vec3 dy = dFdy(v_world_position);

            vec3 normal = normalize(cross(dx,dy));
            vec3 light_dir = normalize(vec3(1.0, 2.0, 3.0));
            float diffuse = max(dot(normal, light_dir), 0);
            
            float ambient = 0.15;
            
            vec3 base_color = vec3(0.55, 0.65, 0.80);

            vec3 color = base_color * (ambient + 0.85 * diffuse);
            
            FragColor = vec4(color, 1.0);
        }
    )";
}

Viewport::Viewport(QWidget* parent)
    : QOpenGLWidget(parent),
    m_original_mesh(MeshProcessing::add_noise(MeshCreator::create_sphere(1.0, 10, 14), 0.15)),
    m_mesh(m_original_mesh) {}

Viewport::~Viewport()
{
    if (!isValid())
        return;

    makeCurrent();
    glDeleteVertexArrays(1, &m_vao);
    glDeleteBuffers(1, &m_vbo);
    glDeleteBuffers(1, &m_ebo);
    glDeleteProgram(m_program);
    doneCurrent();
}

void Viewport::initializeGL()
{
    if (!initializeOpenGLFunctions())
        qFatal("OpenGL initialization failed");

    glClearColor(0.08f, 0.10f, 0.14f, 1.0f);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glFrontFace(GL_CCW);

    // Vertex Shader
    GLuint vs = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vs, 1, &vertexSource, nullptr);
    glCompileShader(vs);

    // Fragment Shader
    GLuint fs = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fs, 1, &fragmentSource, nullptr);
    glCompileShader(fs);

    // Shader Program
    m_program = glCreateProgram();
    glAttachShader(m_program, vs);
    glAttachShader(m_program, fs);
    glLinkProgram(m_program);

    glDeleteShader(vs);
    glDeleteShader(fs);

    m_mvp_location = glGetUniformLocation(
        m_program, "mvp_matrix"
    );

    m_model_location = glGetUniformLocation(
        m_program, "model_matrix"
    );

    // Vertex Array und Vertex Buffer
    glGenVertexArrays(1, &m_vao);
    glGenBuffers(1, &m_vbo);
    glGenBuffers(1, &m_ebo);

    upload_mesh();

    glBindVertexArray(m_vao);

    // Vertex Buffer
    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);

    // Position Attribute
    glVertexAttribPointer(
        0,
        3,
        GL_FLOAT,
        GL_FALSE,
        3 * sizeof(float),
        nullptr
    );

    glEnableVertexAttribArray(0);
    glBindVertexArray(0);
    
}

void Viewport::paintGL()
{
    glClear(GL_COLOR_BUFFER_BIT |
        GL_DEPTH_BUFFER_BIT);

    QMatrix4x4 model;
    model.rotate(30.0f, 1.0f, 0.0f, 0.0f);
    model.rotate(45.0f, 0.0f, 1.0f, 0.0f);

    QMatrix4x4 view;
    view.translate(0.0f, 0.0f, -3.0f);

    QMatrix4x4 mvp = m_projection * view * model;

    glUseProgram(m_program);

    glUniformMatrix4fv(
        m_mvp_location,
        1,
        GL_FALSE,
        mvp.constData()
    );

    glUniformMatrix4fv(
        m_model_location,
        1,
        GL_FALSE,
        model.constData()
    );

    glBindVertexArray(m_vao);

    glDrawElements(
        GL_TRIANGLES,
        m_index_count,
        GL_UNSIGNED_INT,
        nullptr
    );
}

void Viewport::resizeGL(int width, int height)
{
    m_projection.setToIdentity();

    m_projection.perspective(
        45.0f,
        static_cast<float>(width) /
        static_cast<float>(height > 0 ? height : 1),
        0.1f,
        100.0f
    );
}

void Viewport::apply_smoothing(double tau)
{
    m_mesh = MeshProcessing::laplacian_smoothing(
        m_original_mesh, tau);

    if (!isValid())
        return;

    makeCurrent();

    upload_mesh();

    doneCurrent();

    update();
}

void Viewport::upload_mesh()
{
    Eigen::Matrix<float, Eigen::Dynamic, 3, Eigen::RowMajor> vertices = m_mesh.vertices().cast<float>();
    Eigen::Matrix<unsigned int, Eigen::Dynamic, 3, Eigen::RowMajor> indices = m_mesh.faces().cast<unsigned int>();

    m_index_count = static_cast<GLsizei>(indices.size());

    glBindVertexArray(m_vao);
    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    glBufferData(
        GL_ARRAY_BUFFER,
        vertices.size() * sizeof(float),
        vertices.data(),
        GL_DYNAMIC_DRAW
    );
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_ebo);
    glBufferData(
        GL_ELEMENT_ARRAY_BUFFER,
        indices.size() * sizeof(unsigned int),
        indices.data(),
        GL_STATIC_DRAW
    );
    glBindVertexArray(0);
}
