#ifndef STARTSCREEN_H
#define STARTSCREEN_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QPropertyAnimation>
#include <QEvent>

#include <QMap>

class StartScreen : public QWidget
{
    Q_OBJECT

public:
    explicit StartScreen(QWidget *parent = nullptr);

    void animateIn();
    void animateOut();

signals:
    void startGameClicked();
    void leaderboardClicked();
    void settingsClicked();

protected:
    bool eventFilter(QObject *obj, QEvent *event) override;

private:
    QLabel *m_logo;
    QPushButton *m_btnStart;
    QPushButton *m_btnLeaderboard;
    QPushButton *m_btnSettings;
    QMap<QPushButton*, int> m_originalY;

    void setupTextButton(QPushButton *btn, const QString &text);
    void animateFloatUp(QPushButton *btn, bool up);
};

#endif // STARTSCREEN_H
