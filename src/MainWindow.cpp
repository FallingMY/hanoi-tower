#include "MainWindow.h"
#include "ScreenManager.h"
#include "widgets/AnimatedStackedWidget.h"
#include "shaders/PixelBackground.h"
#include "data/LeaderboardDAO.h"

#include <QVBoxLayout>
#include <QResizeEvent>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    m_dao = new LeaderboardDAO(this);
    setupUI();
}

MainWindow::~MainWindow()
{
}

void MainWindow::setupUI()
{
    setWindowTitle("汉诺塔");
    setFixedSize(900, 600);
    setStyleSheet("background-color: #1a1a2e;");

    // Central widget with stacked layers
    auto *central = new QWidget(this);

    // Background: solid color for now (shader commented out for debugging)
    // m_background = new PixelBackground(central);

    // Screen stack with animated transitions
    m_stack = new AnimatedStackedWidget(central);
    m_stack->setGeometry(0, 0, 900, 600);

    setCentralWidget(central);

    // Init screen manager
    m_screenManager = new ScreenManager(m_stack, m_dao, this);

    // Show start screen
    m_screenManager->goToStart();
}
