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

#include "main_window.h"
#include "viewport.h"

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent)
{
    setWindowTitle("Voxel Studio");
    resize(1280, 800);

    setup_viewport();
    setup_menubar();
    setup_dock_widgets();
}

void MainWindow::setup_viewport()
{
    m_viewport = new Viewport(this);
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
