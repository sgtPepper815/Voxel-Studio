#include "viewport.h"
#include "voxel_generator.h"

#include <qevent.h>


namespace
{
    constexpr float vertices[] = {
        -0.5f, -0.5f,  0.5f, // 0
         0.5f, -0.5f,  0.5f, // 1
         0.5f,  0.5f,  0.5f, // 2
        -0.5f,  0.5f,  0.5f, // 3

        -0.5f, -0.5f, -0.5f, // 4
         0.5f, -0.5f, -0.5f, // 5
         0.5f,  0.5f, -0.5f, // 6
        -0.5f,  0.5f, -0.5f  // 7
    };

    constexpr unsigned int indices[] = {
        0, 1, 2, 2, 3, 0, // Front
        5, 4, 7, 7, 6, 5, // Back
        4, 0, 3, 3, 7, 4, // Left
        1, 5, 6, 6, 2, 1, // Right
        3, 2, 6, 6, 7, 3, // Top
        4, 5, 1, 1, 0, 4  // Bottom
    };

    constexpr auto vertexSource = R"(
        #version 410 core

        layout(location = 0) in vec3 aPosition;
        layout(location = 1) in vec3 aInstancePosition;

        uniform mat4 mvp_matrix;

        void main()
        {
            vec3 position = aPosition + aInstancePosition;
            gl_Position = mvp_matrix * vec4(position, 1.0);
        }
    )";

    constexpr auto fragmentSource = R"(
        #version 410 core

        out vec4 FragColor;

        const vec3 colors[6] = vec3[](
        vec3(0.9, 0.3, 0.3),
        vec3(0.3, 0.9, 0.3),
        vec3(0.3, 0.3, 0.9),
        vec3(0.9, 0.9, 0.3),
        vec3(0.3, 0.9, 0.9),
        vec3(0.9, 0.3, 0.9)
    );

        void main()
        {
            int face = gl_PrimitiveID / 2;

            FragColor = vec4(colors[face], 1.0);
        }
    )";
}

Viewport::Viewport(QWidget* parent)
{

}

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

    // Vertex Array und Vertex Buffer
    glGenVertexArrays(1, &m_vao);
    glGenBuffers(1, &m_vbo);
    glGenBuffers(1, &m_ebo);

    glBindVertexArray(m_vao);

    // Vertex Buffer
    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);

    glBufferData(
        GL_ARRAY_BUFFER,
        sizeof(vertices),
        vertices,
        GL_STATIC_DRAW
    );

    // Element Buffer
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_ebo);

    glBufferData(
        GL_ELEMENT_ARRAY_BUFFER,
        sizeof(indices),
        indices,
        GL_STATIC_DRAW
    );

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

    VoxelGrid grid(32, 32, 32);
    VoxelGenerator::generateSphere(grid, glm::vec3(15.0f), 14.0f);
    glGenBuffers(1, &m_vbo_instancing);
    updateInstances(grid);

    qDebug() << "Instance count:" << m_instance_count;

    glVertexAttribPointer(
        1,
        3,
        GL_FLOAT,
        GL_FALSE,
        sizeof(glm::vec3),
        nullptr
    );

    glEnableVertexAttribArray(1);
    glVertexAttribDivisor(1, 1);

}

void Viewport::paintGL()
{
    glClear(GL_COLOR_BUFFER_BIT |
        GL_DEPTH_BUFFER_BIT);

    glm::mat4  model(1.0f);

    glm::mat4  view = camera.viewMatrix();

    glm::mat4  mvp = m_projection * view * model;

    glUseProgram(m_program);

    glUniformMatrix4fv(
        m_mvp_location,
        1,
        GL_FALSE,
        glm::value_ptr(mvp)
    );

    glBindVertexArray(m_vao);

    glDrawElementsInstanced(
        GL_TRIANGLES,
        36,
        GL_UNSIGNED_INT,
        nullptr,
        m_instance_count
    );
}

void Viewport::resizeGL(int width, int height)
{

    m_projection = glm::perspective(
        glm::radians(45.0f),
        static_cast<float>(width) /
        static_cast<float>(height > 0 ? height : 1),
        0.1f,
        1000.0f
    );
}

void Viewport::updateInstances(const VoxelGrid& grid)
{
    std::vector<glm::vec3> instances;
    glm::vec3 center = glm::vec3((grid.getWidth() - 1) / 2.0f, (grid.getHeight() - 1) / 2.0f, (grid.getDepth() - 1) / 2.0f);

    for (int z = 0; z < grid.getDepth(); z++)
    {
        for (int y = 0; y < grid.getHeight(); y++)
        {
            for (int x = 0; x < grid.getWidth(); x++)
            {
                if (grid.isSet(x, y, z))
                {
                    instances.push_back(glm::vec3(x, y, z) - center);
                }
            }
        }
    }

    m_instance_count = instances.size();
    glBindBuffer(GL_ARRAY_BUFFER, m_vbo_instancing);
    glBufferData(
        GL_ARRAY_BUFFER,
        instances.size() * sizeof(glm::vec3),
        instances.data(),
        GL_STATIC_DRAW
    );
}

void Viewport::mousePressEvent(QMouseEvent* event)
{
    last_mouse_position = event->pos();
}

void Viewport::mouseMoveEvent(QMouseEvent* event)
{
    float rotation_sensitivity = 0.5f;

    QPoint delta = event->pos() - last_mouse_position;

    if (event->buttons() && Qt::LeftButton)
    {
        camera.rotate(-delta.x() * rotation_sensitivity, delta.y() * rotation_sensitivity);
        update();
    }


    last_mouse_position = event->pos();
}

void Viewport::wheelEvent(QWheelEvent* event)
{
    float delta = event->angleDelta().y() / 120;
    camera.zoom(delta);

    update();
}
