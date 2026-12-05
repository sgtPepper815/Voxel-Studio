#pragma once
#include <QOpenGLWidget>
#include <QOpenGLFunctions_4_1_Core>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "orbit_camera.h"
#include "voxel_grid.h"
#include "scene.h"

class Viewport : public QOpenGLWidget, protected QOpenGLFunctions_4_1_Core
{
public:
    explicit Viewport(const Scene& scene, QWidget* parent = nullptr);
    ~Viewport() override;

	void setBaseColor(const glm::vec3& color) {
		m_basecolor = color;
		update();
	}
      
    void setAmbientFactor(float value) {
        m_ambientFactor = value;
        update();        
    };

    float getAmbientFactor() const { return m_ambientFactor; }

    void setDiffuseFactor(float value) {
        m_diffuseFactor = value;
        update();
    };

    float getDiffuseFactor() const { return m_diffuseFactor; }

	float getLightPosAzimuth() const { return glm::degrees(m_lightAzimuth); }
	float getLightPosElevation() const { return glm::degrees(m_lightElevation); }
	void setLightPosAzimuth(float value) {
		m_lightAzimuth = glm::radians(value);
		update();
	}
	void setLightPosElevation(float value) {
		m_lightElevation = glm::radians(value);
		update();
	}

    void onGeometryChanged();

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

    glm::vec3 m_basecolor = glm::vec3(0.6f, 0.3f, 0.2f);
    float m_lightAzimuth = glm::radians(25.0f);
    float m_lightElevation = glm::radians(35.0f);
    float m_ambientFactor = 0.3f;
    float m_diffuseFactor = 0.7f;

    const Scene& m_scene;

    bool m_geometryChanged = false;
};