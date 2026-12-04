#pragma once
#include <QOpenGLWidget>
#include <QOpenGLFunctions_4_1_Core>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "orbit_camera.h"
#include "voxel_grid.h"

class Viewport : public QOpenGLWidget, protected QOpenGLFunctions_4_1_Core
{
public:
    explicit Viewport(QWidget* parent = nullptr);
    ~Viewport() override;

protected:
    void initializeGL() override;
    void paintGL() override;
    void resizeGL(int width, int height) override;
    void updateInstances(const VoxelGrid& grid);

private:
    GLuint m_vao = 0;
    GLuint m_vbo = 0;
    GLuint m_vbo_instancing = 0;
    GLuint m_ebo = 0;
    GLuint m_program = 0;
    GLint m_mvp_location = -1;
    glm::mat4 m_projection;

    int m_instance_count = 0;

    void mousePressEvent(QMouseEvent* event);
    void mouseMoveEvent(QMouseEvent* event);
    void wheelEvent(QWheelEvent* event);
    
    OrbitCamera camera;
    QPoint last_mouse_position;
};