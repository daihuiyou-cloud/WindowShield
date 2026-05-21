#pragma once

#include <QString>

class StartupManager final {
public:
    static bool isEnabled();
    static void setEnabled(bool enabled, bool startMinimized);
};
