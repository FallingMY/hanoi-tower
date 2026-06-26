#include "ConfirmButton.h"

#include <QFont>
#include <QFontDatabase>

ConfirmButton::ConfirmButton(const QString &label, QWidget *parent)
    : QPushButton(label, parent)
    , m_label(label)
{
    m_resetTimer = new QTimer(this);
    m_resetTimer->setSingleShot(true);
    m_resetTimer->setInterval(3000);
    connect(m_resetTimer, &QTimer::timeout, this, &ConfirmButton::reset);

    QFont font("Ark Pixel 12px Prop zh_cn");
    font.setPixelSize(12);
    font.setStyleStrategy(QFont::NoAntialias);
    setFont(font);

    setMinimumHeight(40);
    setMinimumWidth(160);
    setCursor(Qt::PointingHandCursor);
    setStyleSheet(
        "ConfirmButton {"
        "  background-color: #0f3460;"
        "  color: #ffffff;"
        "  border: 2px solid #e94560;"
        "  border-radius: 0px;"
        "  padding: 8px 16px;"
        "}"
        "ConfirmButton:hover {"
        "  background-color: #16213e;"
        "}"
    );

    connect(this, &QPushButton::clicked, this, &ConfirmButton::onClicked);
}

void ConfirmButton::reset()
{
    m_awaitingConfirm = false;
    setText(m_label);
    setStyleSheet(
        "ConfirmButton {"
        "  background-color: #0f3460;"
        "  color: #ffffff;"
        "  border: 2px solid #e94560;"
        "  border-radius: 0px;"
        "  padding: 8px 16px;"
        "}"
        "ConfirmButton:hover {"
        "  background-color: #16213e;"
        "}"
    );
}

void ConfirmButton::onClicked()
{
    if (!m_awaitingConfirm) {
        m_awaitingConfirm = true;
        setText("确认?");
        m_resetTimer->start();
        setStyleSheet(
            "ConfirmButton {"
            "  background-color: #e94560;"
            "  color: #ffffff;"
            "  border: 2px solid #ffffff;"
            "  border-radius: 0px;"
            "  padding: 8px 16px;"
            "}"
            "ConfirmButton:hover {"
            "  background-color: #ff6b7a;"
            "}"
        );
    } else {
        m_resetTimer->stop();
        m_awaitingConfirm = false;
        emit confirmed();
    }
}
