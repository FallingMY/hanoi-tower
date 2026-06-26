#ifndef SETTINGSSTORE_H
#define SETTINGSSTORE_H

#include <QObject>
#include <QSettings>

class SettingsStore : public QObject
{
    Q_OBJECT

public:
    static SettingsStore& instance();

    double animationSpeed() const;
    void setAnimationSpeed(double speed);

signals:
    void animationSpeedChanged(double speed);

private:
    SettingsStore();
    QSettings m_settings;
};

#endif // SETTINGSSTORE_H
