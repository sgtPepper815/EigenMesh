#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QDockWidget>
#include <QVBoxLayout>
#include <QLabel>
#include <QSlider>
#include <QSpinBox>
#include <QPushButton>

#include "main_window.h"
#include "viewport.h"

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent)
{
	setWindowTitle("EigenMesh");
	resize(1280, 800);

	setup_viewport();
	setup_menubar();
    setup_dock_widgets();
}

void MainWindow::setup_viewport()
{
	m_viewport = new Viewport;
	setCentralWidget(m_viewport);
}

void MainWindow::setup_menubar()
{
	QMenu* file_menu = menuBar()->addMenu("File");
	QMenu* edit_menu = menuBar()->addMenu("Edit");
	QMenu* view_menu = menuBar()->addMenu("View");
	QMenu* spectral_menu = menuBar()->addMenu("Spectral");

	file_menu->addAction("Open Mesh...");
	file_menu->addAction("Export Mesh...");
	file_menu->addSeparator();

	QAction* exit_action = file_menu->addAction("Exit");

	connect(exit_action, &QAction::triggered,
		this, &QWidget::close);

	edit_menu->addAction("Reset Mesh");

	view_menu->addAction("Wireframe");
	view_menu->addAction("Solid");

	spectral_menu->addAction("Compute Spectrum");
	spectral_menu->addAction("Apply Filter");
}

void MainWindow::setup_dock_widgets()
{
    QDockWidget* dock = new QDockWidget("Spectral Properties", this);
    QWidget* container = new QWidget(dock);
    QVBoxLayout* layout = new QVBoxLayout(container);

    QLabel* eigen_label = new QLabel("Eigenfunctions");
    QSpinBox* eigen_count = new QSpinBox;
    eigen_count->setRange(1, 512);
    eigen_count->setValue(32);

    auto* smoothing_label = new QLabel("Smoothing");
    auto* smoothing_slider = new QSlider(Qt::Horizontal);
    smoothing_slider->setRange(0, 100);
    smoothing_slider->setValue(0);
    connect(smoothing_slider, &QSlider::valueChanged,
        this, [this](int value)
        {
            double tau = (value / 100.0) * 0.05;

            m_viewport->apply_smoothing(tau);
        });

    auto* deformation_label = new QLabel("Deformation");
    auto* deformation_slider = new QSlider(Qt::Horizontal);
    deformation_slider->setRange(-100, 100);
    deformation_slider->setValue(0);

    auto* compute_btn = new QPushButton("Compute Spectrum");
    auto* reset_btn = new QPushButton("Reset Mesh");

    layout->addWidget(eigen_label);
    layout->addWidget(eigen_count);
    layout->addWidget(compute_btn);
    layout->addSpacing(20);
    layout->addWidget(smoothing_label);
    layout->addWidget(smoothing_slider);
    layout->addWidget(deformation_label);
    layout->addWidget(deformation_slider);
    layout->addSpacing(20);
    layout->addWidget(reset_btn);
    layout->addStretch();
    dock->setWidget(container);

    addDockWidget(Qt::RightDockWidgetArea, dock);
    resizeDocks({ dock }, { 280 }, Qt::Horizontal);
}
