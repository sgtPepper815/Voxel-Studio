#include "viewport.h"
#include "voxel_generator.h"

#include <qevent.h>


namespace
{
    float vertices[] = {
        // Position              // Normale

        // +X
         0.5f, -0.5f, -0.5f,     1, 0, 0,
         0.5f,  0.5f, -0.5f,     1, 0, 0,
         0.5f,  0.5f,  0.5f,     1, 0, 0,
         0.5f, -0.5f,  0.5f,     1, 0, 0,

         // -X
         -0.5f, -0.5f,  0.5f,    -1, 0, 0,
         -0.5f,  0.5f,  0.5f,    -1, 0, 0,
         -0.5f,  0.5f, -0.5f,    -1, 0, 0,
         -0.5f, -0.5f, -0.5f,    -1, 0, 0,

         // +Y
         -0.5f,  0.5f, -0.5f,     0, 1, 0,
         -0.5f,  0.5f,  0.5f,     0, 1, 0,
          0.5f,  0.5f,  0.5f,     0, 1, 0,
          0.5f,  0.5f, -0.5f,     0, 1, 0,

          // -Y
          -0.5f, -0.5f,  0.5f,     0,-1, 0,
          -0.5f, -0.5f, -0.5f,     0,-1, 0,
           0.5f, -0.5f, -0.5f,     0,-1, 0,
           0.5f, -0.5f,  0.5f,     0,-1, 0,
           
           // +Z
           -0.5f, -0.5f,  0.5f,     0, 0, 1,
            0.5f, -0.5f,  0.5f,     0, 0, 1,
            0.5f,  0.5f,  0.5f,     0, 0, 1,
           -0.5f,  0.5f,  0.5f,     0, 0, 1,

           // -Z
            0.5f, -0.5f, -0.5f,     0, 0,-1,
           -0.5f, -0.5f, -0.5f,     0, 0,-1,
           -0.5f,  0.5f, -0.5f,     0, 0,-1,
            0.5f,  0.5f, -0.5f,     0, 0,-1
    };

    unsigned int indices[] = {
     0,  1,  2,   0,  2,  3,
     4,  5,  6,   4,  6,  7,
     8,  9, 10,   8, 10, 11,
    12, 13, 14,  12, 14, 15,
    16, 17, 18,  16, 18, 19,
    20, 21, 22,  20, 22, 23
    };

    constexpr auto vertexSource = R"(
        #version 410 core

        layout(location = 0) in vec3 aPosition;
        layout(location = 1) in vec3 aInstancePosition;
        layout(location = 2) in vec3 aNormal;

        uniform mat4 mvp_matrix;

        out vec3 normal;

        void main()
        {
            normal = aNormal;
            vec3 position = aPosition + aInstancePosition;
            gl_Position = mvp_matrix * vec4(position, 1.0);
        }
    )";

    constexpr auto fragmentSource = R"(
        #version 410 core
        
        in vec3 normal;
        out vec4 FragColor;
        
        uniform vec3 baseColor;
        uniform vec3 lightPos;
        uniform float ambientFactor;
        uniform float diffuseFactor;

        void main()
        {
            vec3 normalized_lightPos = normalize(lightPos);
            float diffuse = max(0.0, dot(normalize(normal), normalized_lightPos));

            vec3 color = baseColor * (ambientFactor + diffuseFactor * diffuse);
            FragColor = vec4(color, 1.0f);
        }
    )";
}

Viewport::Viewport(const Scene& scene, QWidget* parent) : QOpenGLWidget(parent), m_scene(scene)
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
    glDeleteBuffers(1, &m_vbo_instancing);
    glDeleteProgram(m_program);

    doneCurrent();
}

void Viewport::onGeometryChanged()
{
    qDebug() << "Geometry changed";
    m_geometryChanged = true;
    update();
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
        6 * sizeof(float),
        nullptr
    );

    glEnableVertexAttribArray(0);

    // Normal Attribute
    glVertexAttribPointer(
        2,
        3,
        GL_FLOAT,
        GL_FALSE,
        6 * sizeof(float),
        (void*)(3*sizeof(float))
    );

    glEnableVertexAttribArray(2);


    glGenBuffers(1, &m_vbo_instancing);

    if (const auto* grid = m_scene.getVoxelGrid())
    {
        updateInstances(*grid);
    }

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
    if (m_geometryChanged)
    {
        if (const auto* grid = m_scene.getVoxelGrid())
        {
            updateInstances(*grid);
        }
        else
        {
            m_instance_count = 0;
        }

        m_geometryChanged = false;
    }

    glClear(GL_COLOR_BUFFER_BIT |
        GL_DEPTH_BUFFER_BIT);

    glm::mat4  model(1.0f);

    glm::mat4  view = camera.viewMatrix();

    glm::mat4  mvp = m_projection * view * model;

    glUseProgram(m_program);

    // set uniforms
    glUniformMatrix4fv(
        m_mvp_location,
        1,
        GL_FALSE,
        glm::value_ptr(mvp)
    );
    glUniform3f(glGetUniformLocation(m_program, "baseColor"), m_basecolor.x, m_basecolor.y, m_basecolor.z);
    glm::vec3 lightPos = glm::vec3(
        cos(m_lightElevation) * sin(m_lightAzimuth),
        sin(m_lightElevation),
        cos(m_lightElevation) * cos(m_lightAzimuth)
    );
    glUniform3f(glGetUniformLocation(m_program, "lightPos"), lightPos.x, lightPos.y, lightPos.z);
    glUniform1f(glGetUniformLocation(m_program, "ambientFactor"), m_ambientFactor);
    glUniform1f(glGetUniformLocation(m_program, "diffuseFactor"), m_diffuseFactor);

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

    if (event->buttons() & Qt::LeftButton)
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
