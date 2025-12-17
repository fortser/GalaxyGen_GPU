#include "MainWindow.h"
#include <QScreen>
#include <iostream>
#include <Qt3DExtras/QForwardRenderer> 

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    view3D = new Qt3DExtras::Qt3DWindow();
    view3D->defaultFrameGraph()->setClearColor(QColor(Qt::black));
    
    QWidget* container3D = QWidget::createWindowContainer(view3D);
    container3D->setMinimumSize(QSize(800, 600));

    rootEntity = new Qt3DCore::QEntity();
    view3D->setRootEntity(rootEntity);

    setupScene();
    setupUi();

    auto centralWidget = new QWidget(this);
    auto mainLayout = new QVBoxLayout(centralWidget);
    
    auto controlsLayout = new QHBoxLayout();
    controlsLayout->addWidget(btnGenerate);
    controlsLayout->addWidget(btnResetView);
    controlsLayout->addWidget(labelInfo);
    controlsLayout->addStretch();

    mainLayout->addLayout(controlsLayout);
    mainLayout->addWidget(container3D, 1);

    setCentralWidget(centralWidget);
    resize(1280, 800);
    setWindowTitle("Galaxy Simulator v3.2 - GPU WORKING");
}

void MainWindow::setupScene() {
    auto camera = view3D->camera();
    camera->lens()->setPerspectiveProjection(45.0f, 16.0f/9.0f, 0.1f, 1000.0f);
    resetCamera();

    cameraController = new Qt3DExtras::QOrbitCameraController(rootEntity);
    cameraController->setCamera(camera);
    cameraController->setLinearSpeed(50.0f); 
    cameraController->setLookSpeed(180.0f);

    particleRenderer = new ParticleRenderer(rootEntity);
}

void MainWindow::setupUi() {
    btnGenerate = new QPushButton("Generate Galaxy", this);
    connect(btnGenerate, &QPushButton::clicked, this, &MainWindow::generateSystem);

    btnResetView = new QPushButton("Reset Camera", this);
    connect(btnResetView, &QPushButton::clicked, this, &MainWindow::resetCamera);

    labelInfo = new QLabel("System Ready", this);
    labelInfo->setStyleSheet("color: white; font-weight: bold; margin-left: 10px;");
}

void MainWindow::generateSystem() {
    std::cout << "[INFO] Generating REAL GALAXY..." << std::endl;
    particles.clear();
    
    // Генерируем настоящую галактику
    // Центр: 0,0,0
    // Масса ядра: 10000
    // Радиус диска: 40.0
    // По часовой стрелке: true
    particles = GalaxyGenerator::generateGalaxy(0.0f, 0.0f, 0.0f, 10000.0f, 40.0f, true);
    
    std::cout << "[INFO] Uploading " << particles.size() << " stars to GPU..." << std::endl;
    particleRenderer->setParticles(particles);

    labelInfo->setText(QString("Stars: %1 | GPU Render").arg(particles.size()));
    
    resetCamera();
    std::cout << "[INFO] Done." << std::endl;
}

void MainWindow::resetCamera() {
    // Смотрим на галактику сверху под углом
    view3D->camera()->setPosition(QVector3D(0.0f, 60.0f, 80.0f));
    view3D->camera()->setViewCenter(QVector3D(0.0f, 0.0f, 0.0f));
    view3D->camera()->setUpVector(QVector3D(0.0f, 1.0f, 0.0f));
}