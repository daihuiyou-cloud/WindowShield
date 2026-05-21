#pragma once

#include "EyeProtectionController.h"

#include <QMainWindow>
#include <QPoint>
#include <QSettings>
#include <QSystemTrayIcon>

class QAction;
class QCheckBox;
class QFrame;
class QLabel;
class QMenu;
class QMouseEvent;
class QPushButton;
class QSlider;

class MainWindow final : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

protected:
    void closeEvent(QCloseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private slots:
    void toggleShield();
    void setDayMode();
    void setNightMode();
    void setStartupEnabled(bool enabled);
    void setStartMinimized(bool enabled);
    void handleTrayActivated(QSystemTrayIcon::ActivationReason reason);
    void updateUi();

private:
    void buildUi();
    void buildTray();
    void applyTheme();
    void loadSettings();
    void saveSettings();
    QString effectText() const;
    QString modeName() const;

    EyeProtectionController m_controller;
    QSettings m_settings;

    QFrame *m_shell = nullptr;
    QLabel *m_appIconLabel = nullptr;
    QLabel *m_statusIconLabel = nullptr;
    QLabel *m_modeIconLabel = nullptr;
    QLabel *m_strengthIconLabel = nullptr;
    QLabel *m_titleLabel = nullptr;
    QLabel *m_screenLabel = nullptr;
    QLabel *m_modeHintLabel = nullptr;
    QLabel *m_strengthValueLabel = nullptr;
    QPushButton *m_toggleButton = nullptr;
    QPushButton *m_dayButton = nullptr;
    QPushButton *m_nightButton = nullptr;
    QSlider *m_strengthSlider = nullptr;
    QLabel *m_effectLabel = nullptr;
    QCheckBox *m_startupCheck = nullptr;
    QCheckBox *m_startMinimizedCheck = nullptr;

    QSystemTrayIcon *m_tray = nullptr;
    QMenu *m_trayMenu = nullptr;
    QAction *m_statusAction = nullptr;
    QAction *m_toggleAction = nullptr;
    QAction *m_dayAction = nullptr;
    QAction *m_nightAction = nullptr;
    bool m_allowExit = false;
    bool m_dragging = false;
    QPoint m_dragPosition;
};
