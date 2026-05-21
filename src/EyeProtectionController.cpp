#include "EyeProtectionController.h"

#include <QApplication>
#include <QGuiApplication>
#include <QPainter>
#include <QScreen>

FilterOverlay::FilterOverlay(QScreen *screen)
    : QWidget(nullptr), m_screen(screen)
{
    setAttribute(Qt::WA_TransparentForMouseEvents);
    setAttribute(Qt::WA_NoSystemBackground);
    setAttribute(Qt::WA_TranslucentBackground);
    setWindowFlags(Qt::Tool
                   | Qt::FramelessWindowHint
                   | Qt::WindowStaysOnTopHint
                   | Qt::WindowTransparentForInput
                   | Qt::WindowDoesNotAcceptFocus);
    syncGeometry();
}

void FilterOverlay::setFilter(int strength, ShieldMode mode)
{
    m_strength = qBound(0, strength, 100);
    m_mode = mode;
    update();
}

void FilterOverlay::syncGeometry()
{
    if (!m_screen) {
        return;
    }
    setGeometry(m_screen->geometry());
}

void FilterOverlay::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event)

    const double normalized = qBound(0, m_strength, 100) / 100.0;
    const int warmAlpha = m_mode == ShieldMode::Day
        ? static_cast<int>(12 + normalized * 58)
        : static_cast<int>(34 + normalized * 96);
    const int dimAlpha = m_mode == ShieldMode::Day
        ? static_cast<int>(normalized * 18)
        : static_cast<int>(8 + normalized * 42);

    QPainter painter(this);
    painter.fillRect(rect(), QColor(255, 178, 84, warmAlpha));
    if (dimAlpha > 0) {
        painter.fillRect(rect(), QColor(0, 0, 0, dimAlpha));
    }
}

EyeProtectionController::EyeProtectionController(QObject *parent)
    : QObject(parent)
{
    connect(qApp, &QGuiApplication::screenAdded, this, &EyeProtectionController::refreshScreens);
    connect(qApp, &QGuiApplication::screenRemoved, this, &EyeProtectionController::refreshScreens);
    refreshScreens();
}

EyeProtectionController::~EyeProtectionController()
{
    clearOverlays();
}

bool EyeProtectionController::enabled() const
{
    return m_enabled;
}

ShieldMode EyeProtectionController::mode() const
{
    return m_mode;
}

int EyeProtectionController::strength() const
{
    return m_strength;
}

int EyeProtectionController::protectedScreenCount() const
{
    return m_enabled ? QGuiApplication::screens().size() : 0;
}

void EyeProtectionController::setEnabled(bool enabled)
{
    if (m_enabled == enabled) {
        return;
    }
    m_enabled = enabled;
    apply();
    emit stateChanged();
    emit screenCountChanged(protectedScreenCount());
}

void EyeProtectionController::setMode(ShieldMode mode)
{
    if (m_mode == mode) {
        return;
    }
    m_mode = mode;
    apply();
    emit stateChanged();
}

void EyeProtectionController::setStrength(int strength)
{
    const int bounded = qBound(0, strength, 100);
    if (m_strength == bounded) {
        return;
    }
    m_strength = bounded;
    apply();
    emit stateChanged();
}

void EyeProtectionController::refreshScreens()
{
    clearOverlays();

    const auto screens = QGuiApplication::screens();
    for (QScreen *screen : screens) {
        auto *overlay = new FilterOverlay(screen);
        overlay->setFilter(m_strength, m_mode);
        m_overlays.append(overlay);
    }

    apply();
    emit screenCountChanged(protectedScreenCount());
    emit stateChanged();
}

void EyeProtectionController::apply()
{
    for (FilterOverlay *overlay : qAsConst(m_overlays)) {
        overlay->syncGeometry();
        overlay->setFilter(m_strength, m_mode);
        overlay->setVisible(m_enabled);
        if (m_enabled) {
            overlay->raise();
        }
    }
}

void EyeProtectionController::clearOverlays()
{
    for (FilterOverlay *overlay : qAsConst(m_overlays)) {
        overlay->hide();
        overlay->deleteLater();
    }
    m_overlays.clear();
}
