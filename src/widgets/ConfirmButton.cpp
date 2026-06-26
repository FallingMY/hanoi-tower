#include "ConfirmButton.h"

#include <QTimer>

ConfirmButton::ConfirmButton(const QString &label, QWidget *parent)
    : QPushButton(label, parent)
    , m_label(label)
{
    m_resetTimer = new QTimer(this);
    m_resetTimer->setSingleShot(true);
    m_resetTimer->setInterval(3000);
    connect(m_resetTimer, &QTimer::timeout, this, &ConfirmButton::reset);

    setMinimumHeight(40);
    setMinimumWidth(160);
    setCursor(Qt::PointingHandCursor);

    setStyleSheet(
        "QPushButton { background-color: #24242C; color: #FFFFFF; "
        "  border: 2px solid #FFFFFF; }"
        "QPushButton:hover { background-color: #3A86FF; }"
    );

    connect(this, &QPushButton::clicked, this, &ConfirmButton::onClicked);
}

void ConfirmButton::reset()
{
    m_awaitingConfirm = false;
    setText(m_label);
    setStyleSheet(
        "QPushButton { background-color: #24242C; color: #FFFFFF; "
        "  border: 2px solid #FFFFFF; }"
        "QPushButton:hover { background-color: #3A86FF; }"
    );
}

void ConfirmButton::onClicked()
{
    if (!m_awaitingConfirm) {
        m_awaitingConfirm = true;
        setText("确认?");
        m_resetTimer->start();
        setStyleSheet(
            "QPushButton { background-color: #D90429; color: #FFFFFF; "
            "  border: 2px solid #FFFFFF; }"
            "QPushButton:hover { background-color: #E63946; }"
        );
    } else {
        m_resetTimer->stop();
        m_awaitingConfirm = false;
        emit confirmed();
    }
}
