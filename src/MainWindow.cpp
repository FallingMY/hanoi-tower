#include "MainWindow.h"
#include "ScreenManager.h"
#include "widgets/AnimatedStackedWidget.h"
#include "shaders/PixelBackground.h"
#include "data/LeaderboardDAO.h"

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

    // PixelBackground as central widget — renders GL content
    m_background = new PixelBackground(this);
    m_background->setGeometry(0, 0, 900, 600);
    setCentralWidget(m_background);

    // UI overlay: AnimatedStackedWidget as child of PixelBackground
    // This ensures GL renders behind, Qt widgets render on top
    m_stack = new AnimatedStackedWidget(m_background);
    m_stack->setGeometry(0, 0, 900, 600);
    m_stack->setAttribute(Qt::WA_TranslucentBackground);
    m_stack->setStyleSheet("background: transparent;");

    // Init screen manager
    m_screenManager = new ScreenManager(m_stack, m_dao, this);

    // Show start screen
    m_screenManager->goToStart();
}
