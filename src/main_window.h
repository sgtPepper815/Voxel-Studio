#pragma once
#include <QMainWindow.h>

#include "viewport.h"

class MainWindow : public QMainWindow
{
public:
	explicit MainWindow(QWidget* parent = nullptr);
private:
	void setup_viewport();
	void setup_menubar();
	void setup_dock_widgets();

	Viewport* m_viewport = nullptr;
};
