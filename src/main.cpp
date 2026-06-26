#include <QApplication>
#include <QFontDatabase>
#include <QFont>
#include <QDebug>

#include "MainWindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName("HanoiTower");
    app.setOrganizationName("HanoiTower");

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

    // Set default font using actual family name from loaded font
    if (!fontFamily.isEmpty()) {
        QFont defaultFont(fontFamily, 12);
        defaultFont.setStyleStrategy(QFont::NoAntialias);
        app.setFont(defaultFont);
    }

    MainWindow window;
    window.show();

    return app.exec();
}
