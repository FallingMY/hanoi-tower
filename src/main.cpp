#include <QApplication>
#include <QFontDatabase>
#include <QFont>
#include <QDebug>

#include "MainWindow.h"

static const char *kGlobalStyleSheet = R"(
    /* Global pixel-art theme — color guide: doc/ui-colors.md */

    QMainWindow {
        background-color: #121214;
    }

    /* ——— Buttons ——— */
    QPushButton {
        font-family: "Ark Pixel 12px Prop zh_cn";
        font-size: 12px;
        color: #FFFFFF;
        background-color: #3A86FF;
        border: 2px solid #FFFFFF;
        border-top-color: #FFFFFF;
        border-left-color: #FFFFFF;
        border-bottom-color: #000000;
        border-right-color: #000000;
        padding: 6px 14px;
        min-height: 36px;
    }
    QPushButton:hover {
        background-color: #2A6FD9;
        border-top-color: #3A86FF;
        border-left-color: #3A86FF;
    }
    QPushButton:pressed {
        background-color: #1A4FA0;
        border-top-color: #000000;
        border-left-color: #000000;
        border-bottom-color: #FFFFFF;
        border-right-color: #FFFFFF;
    }
    QPushButton:disabled {
        background-color: #24242C;
        color: #8D99AE;
        border-color: #24242C;
    }

    /* ——— Labels ——— */
    QLabel {
        color: #FFFFFF;
        background: transparent;
    }

    /* ——— SpinBox ——— */
    QSpinBox {
        background-color: #121214;
        color: #FFFFFF;
        border: 2px solid #3A86FF;
        padding: 4px;
        min-height: 30px;
    }
    QSpinBox::up-button, QSpinBox::down-button {
        background-color: #24242C;
        border: none;
        width: 20px;
    }
    QSpinBox::up-arrow { width: 0; }
    QSpinBox::down-arrow { width: 0; }
    QSpinBox::up-button:hover, QSpinBox::down-button:hover {
        background-color: #3A86FF;
    }

    /* ——— Table (Leaderboard) ——— */
    QTableWidget {
        background-color: #121214;
        color: #FFFFFF;
        border: 2px solid #24242C;
        gridline-color: #24242C;
        font-family: "Ark Pixel 12px Prop zh_cn";
        font-size: 12px;
    }
    QTableWidget::item {
        padding: 4px 8px;
    }
    QTableWidget::item:selected {
        background-color: #3A86FF;
    }
    QHeaderView::section {
        background-color: #24242C;
        color: #FFFFFF;
        border: 1px solid #121214;
        padding: 4px;
        font-family: "Ark Pixel 12px Prop zh_cn";
        font-size: 12px;
    }

    /* ——— ScrollBar (pixel style) ——— */
    QScrollBar:vertical {
        background: #121214;
        width: 12px;
        border: none;
    }
    QScrollBar::handle:vertical {
        background: #24242C;
        min-height: 20px;
    }
    QScrollBar::handle:vertical:hover {
        background: #3A86FF;
    }
    QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical {
        height: 0;
    }
)";

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName("HanoiTower");
    app.setOrganizationName("HanoiTower");

    // Global pixel-art stylesheet
    app.setStyleSheet(kGlobalStyleSheet);

    // Load pixel font from resources
    QString fontPath = ":/fonts/ark-pixel-12px-proportional-zh_cn.ttf";
    int fontId = QFontDatabase::addApplicationFont(fontPath);
    if (fontId < 0) {
        qWarning() << "Failed to load Chinese font, trying Latin...";
        fontPath = ":/fonts/ark-pixel-12px-proportional-latin.ttf";
        fontId = QFontDatabase::addApplicationFont(fontPath);
    }

    QString fontFamily;
    if (fontId >= 0) {
        QStringList families = QFontDatabase::applicationFontFamilies(fontId);
        qDebug() << "Loaded font families:" << families;
        if (!families.isEmpty())
            fontFamily = families.first();
    } else {
        qWarning() << "Failed to load pixel font!";
    }

    // Set default font
    if (!fontFamily.isEmpty()) {
        QFont defaultFont(fontFamily, 12);
        defaultFont.setStyleStrategy(QFont::NoAntialias);
        app.setFont(defaultFont);
    }

    MainWindow window;
    window.show();

    return app.exec();
}

