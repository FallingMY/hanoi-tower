#include "SettingsStore.h"

SettingsStore& SettingsStore::instance()
{
    static SettingsStore store;
    return store;
}

SettingsStore::SettingsStore()
    : QObject(nullptr)
    , m_settings("HanoiTower", "HanoiTower")
{
}

double SettingsStore::animationSpeed() const
{
    return m_settings.value("animationSpeed", 2.0).toDouble();
}

void SettingsStore::setAnimationSpeed(double speed)
{
    if (speed != animationSpeed()) {
        m_settings.setValue("animationSpeed", speed);
        emit animationSpeedChanged(speed);
    }
}
