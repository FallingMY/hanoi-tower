#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class AnimatedStackedWidget;
class PixelBackground;
class ScreenManager;
class LeaderboardDAO;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    void setupUI();

    PixelBackground *m_background = nullptr;
    AnimatedStackedWidget *m_stack = nullptr;
    ScreenManager *m_screenManager = nullptr;
    LeaderboardDAO *m_dao = nullptr;
};

#endif // MAINWINDOW_H
