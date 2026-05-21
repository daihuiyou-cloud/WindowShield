#include "StartupManager.h"

#include <QCoreApplication>
#include <QDir>
#include <QSettings>

namespace {
constexpr auto kRunKey = "HKEY_CURRENT_USER\\Software\\Microsoft\\Windows\\CurrentVersion\\Run";
constexpr auto kAppName = "WindowShield";
}

bool StartupManager::isEnabled()
{
    QSettings settings(kRunKey, QSettings::NativeFormat);
    return settings.contains(kAppName);
}

void StartupManager::setEnabled(bool enabled, bool startMinimized)
{
    QSettings settings(kRunKey, QSettings::NativeFormat);
    if (!enabled) {
        settings.remove(kAppName);
        return;
    }

    const QString executable = QDir::toNativeSeparators(QCoreApplication::applicationFilePath());
    const QString command = startMinimized
        ? QString("\"%1\" --minimized").arg(executable)
        : QString("\"%1\"").arg(executable);
    settings.setValue(kAppName, command);
}
