#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QDockWidget>
#include <QVBoxLayout>
#include <QLabel>
#include <QSlider>
#include <QSpinBox>
#include <QPushButton>
#include <QColorDialog>
#include <QColor>
#include <QComboBox>

#include "main_window.h"
#include "viewport.h"

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent)
{
    setWindowTitle("Voxel Studio");
    resize(1280, 800);

    m_scene.createVoxelGrid(32, 32, 32);
    m_scene.createVoxelSphere(glm::vec3(15.5f), 14.0f);

    setup_viewport();
    setup_menubar();
    setup_dock_widgets();
}

void MainWindow::setup_viewport()
{
    m_viewport = new Viewport(m_scene, this);
    setCentralWidget(m_viewport);
}

void MainWindow::setup_menubar()
{
    QMenu* file_menu = menuBar()->addMenu("File");
    QMenu* edit_menu = menuBar()->addMenu("Edit");
    QMenu* view_menu = menuBar()->addMenu("View");

    file_menu->addAction("Open Mesh...");
    file_menu->addAction("Export Mesh...");
    file_menu->addSeparator();

    QAction* exit_action = file_menu->addAction("Exit");

    connect(exit_action, &QAction::triggered,
        this, &QWidget::close);

    edit_menu->addAction("Reset Mesh");

    view_menu->addAction("Wireframe");
    view_menu->addAction("Solid");
}

void MainWindow::setup_dock_widgets()
{
    QDockWidget* dock = new QDockWidget("Properties", this);
    dock->setFeatures(dock->features() & ~QDockWidget::DockWidgetClosable);
    QWidget* container = new QWidget(dock);
    QVBoxLayout* layout = new QVBoxLayout(container);

    auto* resolution_size_label = new QLabel("Resolution Size");
    auto* resolution_size_slider = new QSlider(Qt::Horizontal);
    resolution_size_slider->setRange(16, 128);
    resolution_size_slider->setValue(32);
    layout->addWidget(resolution_size_label);
    layout->addWidget(resolution_size_slider);

    auto* radius_label = new QLabel("Mesh Radius");
    auto* radius_slider = new QSlider(Qt::Horizontal);
    radius_slider->setRange(1, m_scene.getVoxelGrid()->getWidth() / 2);
    radius_slider->setValue(1);
    layout->addWidget(radius_label);
    layout->addWidget(radius_slider);

    connect(resolution_size_slider, &QSlider::valueChanged,
        this, [radius_slider](int value)
        {
            radius_slider->setMaximum(value / 2);
        });

    auto* shape_label = new QLabel("Shape");
    auto* shape_combo = new QComboBox;
    shape_combo->addItem("Sphere");
    shape_combo->addItem("Cube");
    shape_combo->addItem("Torus");
    shape_combo->addItem("Cylinder");
    layout->addWidget(shape_label);
    layout->addWidget(shape_combo);

    auto* generate_button = new QPushButton("Generate Mesh");
    connect(generate_button, &QPushButton::clicked,
        this, [this, resolution_size_slider, radius_slider]()
        {
            int resolution = resolution_size_slider->value();
            glm::vec3 center((resolution - 1) / 2.0f);
            m_scene.createVoxelGrid(resolution, resolution, resolution);
            m_scene.createVoxelSphere(center, radius_slider->value());
            emit geometryChanged();
        });
    layout->addWidget(generate_button);

    connect(this, &MainWindow::geometryChanged,
        m_viewport, &Viewport::onGeometryChanged);

    auto* colorButton_label = new QLabel("Base Color");
    auto* colorButton = new QPushButton(this);
    colorButton->setFixedSize(60, 25);
    colorButton->setStyleSheet("background-color: #994C33;");
    connect(colorButton, &QPushButton::clicked, this, [this, colorButton]()
        {
            QColor color = QColorDialog::getColor(
                QColor("#994C33"), this
            );

            if (color.isValid())
            {
                colorButton->setStyleSheet(
                    QString("background-color: %1;").arg(color.name())
                );

				if (m_viewport) {
					m_viewport->setBaseColor(glm::vec3(color.redF(), color.greenF(), color.blueF()));
				}

            }
        });

    auto* lightpos_azimuth_label = new QLabel("Light Position Azimuth");
    auto* lightpos_azimuth_slider = new QSlider(Qt::Horizontal);
    lightpos_azimuth_slider->setRange(0, 360);
    lightpos_azimuth_slider->setValue(static_cast<int>(m_viewport->getLightPosAzimuth()));
	connect(lightpos_azimuth_slider, &QSlider::valueChanged,
		this, [this](int value)
		{
			m_viewport->setLightPosAzimuth(static_cast<float>(value));
		});

    auto* lightpos_elevation_label = new QLabel("Light Position Elevation");
    auto* lightpos_elevation_slider = new QSlider(Qt::Horizontal);
    lightpos_elevation_slider->setRange(-90, 90);
    lightpos_elevation_slider->setValue(static_cast<int>(m_viewport->getLightPosElevation()));
	connect(lightpos_elevation_slider, &QSlider::valueChanged,
		this, [this](int value)
		{
			m_viewport->setLightPosElevation(static_cast<float>(value));
		});

    auto* ambientfactor_label = new QLabel("Ambient Factor");
    auto* ambientfactor_slider = new QSlider(Qt::Horizontal);
    ambientfactor_slider->setRange(0, 100);
    ambientfactor_slider->setValue(static_cast<int>(m_viewport->getAmbientFactor() * 100));
    connect(ambientfactor_slider, &QSlider::valueChanged,
        this, [this](int value)
        {
            m_viewport->setAmbientFactor(value / 100.0f);
        });

    auto* diffuse_label = new QLabel("Diffuse Factor");
    auto* diffuse_slider = new QSlider(Qt::Horizontal);
    diffuse_slider->setRange(0, 100);
    diffuse_slider->setValue(static_cast<int>(m_viewport->getDiffuseFactor() * 100));
	connect(diffuse_slider, &QSlider::valueChanged,
		this, [this](int value)
		{
			m_viewport->setDiffuseFactor(value / 100.0f);
		});

    layout->addWidget(colorButton_label);
    layout->addWidget(colorButton);
	layout->addWidget(lightpos_azimuth_label);
    layout->addWidget(lightpos_azimuth_slider);
    layout->addWidget(lightpos_elevation_label);
    layout->addWidget(lightpos_elevation_slider);
    layout->addWidget(ambientfactor_label);
    layout->addWidget(ambientfactor_slider);
    layout->addWidget(diffuse_label);
    layout->addWidget(diffuse_slider);
    layout->addSpacing(20);
    layout->addStretch();
    dock->setWidget(container);

    addDockWidget(Qt::RightDockWidgetArea, dock);
    resizeDocks({ dock }, { 280 }, Qt::Horizontal);
}
