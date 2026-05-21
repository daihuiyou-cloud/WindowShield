#pragma once

#include <QColor>
#include <QObject>
#include <QVector>
#include <QWidget>

class QScreen;

enum class ShieldMode {
    Day,
    Night
};

class FilterOverlay final : public QWidget {
    Q_OBJECT

public:
    explicit FilterOverlay(QScreen *screen);

    void setFilter(int strength, ShieldMode mode);
    void syncGeometry();

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    QScreen *m_screen = nullptr;
    int m_strength = 45;
    ShieldMode m_mode = ShieldMode::Day;
};

class EyeProtectionController final : public QObject {
    Q_OBJECT

public:
    explicit EyeProtectionController(QObject *parent = nullptr);
    ~EyeProtectionController() override;

    bool enabled() const;
    ShieldMode mode() const;
    int strength() const;
    int protectedScreenCount() const;

public slots:
    void setEnabled(bool enabled);
    void setMode(ShieldMode mode);
    void setStrength(int strength);
    void refreshScreens();

signals:
    void stateChanged();
    void screenCountChanged(int count);

private:
    void apply();
    void clearOverlays();

    bool m_enabled = true;
    ShieldMode m_mode = ShieldMode::Day;
    int m_strength = 45;
    QVector<FilterOverlay *> m_overlays;
};
