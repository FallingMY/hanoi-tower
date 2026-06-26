#ifndef CONFIRMBUTTON_H
#define CONFIRMBUTTON_H

#include <QPushButton>
#include <QTimer>

class ConfirmButton : public QPushButton
{
    Q_OBJECT

public:
    explicit ConfirmButton(const QString &label, QWidget *parent = nullptr);

    void reset();

signals:
    void confirmed();

private slots:
    void onClicked();

private:
    QString m_label;
    bool m_awaitingConfirm = false;
    QTimer *m_resetTimer;
};

#endif // CONFIRMBUTTON_H
