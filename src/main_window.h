#pragma once
#include <QMainWindow.h>
#include <QObject>

#include "viewport.h"
#include "scene.h"





class MainWindow : public QMainWindow
{
	Q_OBJECT

public:
	explicit MainWindow(QWidget* parent = nullptr);
private:
	void setup_viewport();
	void setup_menubar();
	void setup_dock_widgets();

	Scene m_scene;
	Viewport* m_viewport = nullptr;

signals:
	void geometryChanged();
};
