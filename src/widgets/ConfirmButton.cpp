#include "ConfirmButton.h"
#include <QTimer>

ConfirmButton::ConfirmButton(const QString &label, QWidget *parent)
    : QPushButton(label, parent), m_label(label)
{
    m_resetTimer = new QTimer(this);
    m_resetTimer->setSingleShot(true);
    m_resetTimer->setInterval(3000);
    connect(m_resetTimer, &QTimer::timeout, this, &ConfirmButton::reset);

    setCursor(Qt::PointingHandCursor);
    setStyleSheet(
        "QPushButton { color: #FFFFFF; background: transparent; border: none; }"
        "QPushButton:hover { color: #3A86FF; }"
    );
    connect(this, &QPushButton::clicked, this, &ConfirmButton::onClicked);
}

void ConfirmButton::reset()
{
    m_awaitingConfirm = false;
    setText(m_label);
    setStyleSheet(
        "QPushButton { color: #FFFFFF; background: transparent; border: none; }"
        "QPushButton:hover { color: #3A86FF; }"
    );
}

void ConfirmButton::onClicked()
{
    if (!m_awaitingConfirm) {
        m_awaitingConfirm = true;
        setText("确认?");
        m_resetTimer->start();
        setStyleSheet(
            "QPushButton { color: #D90429; background: transparent; border: none; }"
            "QPushButton:hover { color: #E63946; }"
        );
    } else {
        m_resetTimer->stop();
        m_awaitingConfirm = false;
        emit confirmed();
    }
}
