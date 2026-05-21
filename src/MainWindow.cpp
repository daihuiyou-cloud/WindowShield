#include "MainWindow.h"

#include "StartupManager.h"

#include <QAction>
#include <QApplication>
#include <QCheckBox>
#include <QCloseEvent>
#include <QFont>
#include <QFrame>
#include <QGraphicsDropShadowEffect>
#include <QHBoxLayout>
#include <QLabel>
#include <QLinearGradient>
#include <QMenu>
#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>
#include <QPushButton>
#include <QScreen>
#include <QSlider>
#include <QStyle>
#include <QSystemTrayIcon>
#include <QVBoxLayout>

namespace {

enum class IconKind {
    AppShield,
    StatusOn,
    StatusOff,
    Moon,
    Sun,
    Strength
};

QPixmap makeIcon(IconKind kind, int size)
{
    QPixmap pixmap(size, size);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);

    const QRectF bounds(1, 1, size - 2, size - 2);
    const QPointF center = bounds.center();

    if (kind == IconKind::AppShield) {
        QPainterPath shield;
        shield.moveTo(center.x(), size * 0.12);
        shield.cubicTo(size * 0.33, size * 0.2, size * 0.24, size * 0.2, size * 0.18, size * 0.22);
        shield.lineTo(size * 0.18, size * 0.48);
        shield.cubicTo(size * 0.18, size * 0.72, size * 0.34, size * 0.86, center.x(), size * 0.94);
        shield.cubicTo(size * 0.66, size * 0.86, size * 0.82, size * 0.72, size * 0.82, size * 0.48);
        shield.lineTo(size * 0.82, size * 0.22);
        shield.cubicTo(size * 0.68, size * 0.2, size * 0.67, size * 0.2, center.x(), size * 0.12);
        QLinearGradient gradient(bounds.topLeft(), bounds.bottomRight());
        gradient.setColorAt(0, QColor("#60A5FA"));
        gradient.setColorAt(1, QColor("#1D4ED8"));
        painter.fillPath(shield, gradient);
        painter.setPen(QPen(QColor("#93C5FD"), 1.4));
        painter.drawPath(shield);
        painter.setPen(QPen(QColor("#DCEBFF"), 2.2, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        painter.drawLine(QPointF(size * 0.38, size * 0.52), QPointF(size * 0.47, size * 0.61));
        painter.drawLine(QPointF(size * 0.47, size * 0.61), QPointF(size * 0.65, size * 0.39));
        return pixmap;
    }

    if (kind == IconKind::StatusOn || kind == IconKind::StatusOff) {
        const bool on = kind == IconKind::StatusOn;
        QRadialGradient glow(center, size * 0.48);
        glow.setColorAt(0, on ? QColor("#2B6FEA") : QColor("#4B7A37"));
        glow.setColorAt(1, on ? QColor("#102C58") : QColor("#1C3522"));
        painter.setBrush(glow);
        painter.setPen(QPen(on ? QColor("#2F80ED") : QColor("#315A31"), 1.2));
        painter.drawEllipse(bounds.adjusted(2, 2, -2, -2));

        QPainterPath shield;
        shield.moveTo(center.x(), size * 0.26);
        shield.lineTo(size * 0.68, size * 0.34);
        shield.lineTo(size * 0.68, size * 0.54);
        shield.cubicTo(size * 0.68, size * 0.68, size * 0.59, size * 0.77, center.x(), size * 0.84);
        shield.cubicTo(size * 0.41, size * 0.77, size * 0.32, size * 0.68, size * 0.32, size * 0.54);
        shield.lineTo(size * 0.32, size * 0.34);
        shield.closeSubpath();
        QLinearGradient shieldGradient(QPointF(size * 0.28, size * 0.26), QPointF(size * 0.72, size * 0.84));
        shieldGradient.setColorAt(0, QColor("#BFE0FF"));
        shieldGradient.setColorAt(1, QColor("#67A6FF"));
        painter.fillPath(shield, shieldGradient);

        painter.setPen(QPen(QColor("#0F172A"), size * 0.045, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        if (on) {
            painter.drawLine(QPointF(size * 0.4, size * 0.54), QPointF(size * 0.48, size * 0.63));
            painter.drawLine(QPointF(size * 0.48, size * 0.63), QPointF(size * 0.64, size * 0.43));
        } else {
            painter.drawLine(QPointF(size * 0.38, size * 0.64), QPointF(size * 0.64, size * 0.38));
            painter.drawLine(QPointF(size * 0.39, size * 0.39), QPointF(size * 0.63, size * 0.63));
        }
        return pixmap;
    }

    if (kind == IconKind::Moon) {
        painter.setBrush(QColor("#1E3A70"));
        painter.setPen(Qt::NoPen);
        painter.drawRoundedRect(bounds, size * 0.18, size * 0.18);
        painter.setBrush(QColor("#A7C7FF"));
        painter.drawEllipse(QRectF(size * 0.29, size * 0.24, size * 0.44, size * 0.44));
        painter.setBrush(QColor("#1E3A70"));
        painter.drawEllipse(QRectF(size * 0.42, size * 0.16, size * 0.44, size * 0.44));
        return pixmap;
    }

    if (kind == IconKind::Sun || kind == IconKind::Strength) {
        painter.setBrush(QColor("#263552"));
        painter.setPen(Qt::NoPen);
        painter.drawRoundedRect(bounds, size * 0.18, size * 0.18);
        painter.setPen(QPen(QColor("#BFD1F0"), 1.8, Qt::SolidLine, Qt::RoundCap));
        for (int i = 0; i < 8; ++i) {
            painter.save();
            painter.translate(center);
            painter.rotate(i * 45);
            painter.drawLine(QPointF(0, -size * 0.35), QPointF(0, -size * 0.28));
            painter.restore();
        }
        painter.setBrush(QColor("#D8E7FF"));
        painter.setPen(Qt::NoPen);
        painter.drawEllipse(QRectF(size * 0.38, size * 0.38, size * 0.24, size * 0.24));
        return pixmap;
    }

    return pixmap;
}

QIcon makeTrayIcon(bool enabled, ShieldMode mode)
{
    Q_UNUSED(mode)
    return QIcon(makeIcon(enabled ? IconKind::StatusOn : IconKind::StatusOff, 64));
}

QPushButton *makeWindowButton(const QString &text)
{
    auto *button = new QPushButton(text);
    button->setObjectName("windowButton");
    button->setFixedSize(32, 30);
    button->setCursor(Qt::PointingHandCursor);
    return button;
}

QFrame *makePanel(const QString &objectName)
{
    auto *panel = new QFrame;
    panel->setObjectName(objectName);
    return panel;
}

void repolish(QWidget *widget)
{
    widget->style()->unpolish(widget);
    widget->style()->polish(widget);
}

}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
      m_settings("WindowShield", "WindowShield")
{
    setWindowFlags(Qt::Window | Qt::FramelessWindowHint);
    setAttribute(Qt::WA_TranslucentBackground);

    buildUi();
    buildTray();
    loadSettings();

    connect(&m_controller, &EyeProtectionController::stateChanged, this, &MainWindow::updateUi);
    connect(&m_controller, &EyeProtectionController::screenCountChanged, this, &MainWindow::updateUi);
    connect(qApp, &QCoreApplication::aboutToQuit, this, &MainWindow::saveSettings);

    updateUi();
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    if (m_allowExit) {
        saveSettings();
        QMainWindow::closeEvent(event);
        return;
    }

    hide();
    event->ignore();
}

void MainWindow::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton && event->pos().y() <= 76) {
        m_dragging = true;
        m_dragPosition = event->globalPos() - frameGeometry().topLeft();
        event->accept();
        return;
    }

    QMainWindow::mousePressEvent(event);
}

void MainWindow::mouseMoveEvent(QMouseEvent *event)
{
    if (m_dragging && (event->buttons() & Qt::LeftButton)) {
        move(event->globalPos() - m_dragPosition);
        event->accept();
        return;
    }

    QMainWindow::mouseMoveEvent(event);
}

void MainWindow::mouseReleaseEvent(QMouseEvent *event)
{
    m_dragging = false;
    QMainWindow::mouseReleaseEvent(event);
}

void MainWindow::toggleShield()
{
    m_controller.setEnabled(!m_controller.enabled());
    saveSettings();
}

void MainWindow::setDayMode()
{
    m_controller.setMode(ShieldMode::Day);
    saveSettings();
}

void MainWindow::setNightMode()
{
    m_controller.setMode(ShieldMode::Night);
    saveSettings();
}

void MainWindow::setStartupEnabled(bool enabled)
{
    StartupManager::setEnabled(enabled, m_startMinimizedCheck->isChecked());
    m_startupCheck->setChecked(StartupManager::isEnabled());
}

void MainWindow::setStartMinimized(bool enabled)
{
    m_settings.setValue("startMinimized", enabled);
    if (m_startupCheck->isChecked()) {
        StartupManager::setEnabled(true, enabled);
    }
}

void MainWindow::handleTrayActivated(QSystemTrayIcon::ActivationReason reason)
{
    if (reason != QSystemTrayIcon::Trigger) {
        return;
    }

    if (isVisible()) {
        hide();
        return;
    }

    showNormal();
    activateWindow();
    raise();
}

void MainWindow::updateUi()
{
    const bool enabled = m_controller.enabled();
    const int screenTotal = qApp->screens().size();
    const int protectedCount = m_controller.protectedScreenCount();

    m_titleLabel->setText(enabled ? QStringLiteral("护眼已开启") : QStringLiteral("护眼已关闭"));
    m_screenLabel->setText(enabled
        ? QStringLiteral("%1 块显示器已同步护眼").arg(protectedCount)
        : QStringLiteral("%1 块显示器未应用护眼").arg(screenTotal));

    m_statusIconLabel->setPixmap(makeIcon(enabled ? IconKind::StatusOn : IconKind::StatusOff, 104));
    m_toggleButton->setText(enabled ? QStringLiteral("开启中") : QStringLiteral("已关闭"));
    m_toggleButton->setProperty("enabledState", enabled);

    const bool night = m_controller.mode() == ShieldMode::Night;
    m_dayButton->setChecked(!night);
    m_nightButton->setChecked(night);
    m_modeIconLabel->setPixmap(makeIcon(night ? IconKind::Moon : IconKind::Sun, 30));
    m_modeHintLabel->setText(night
        ? QStringLiteral("夜间模式可减少蓝光，缓解视觉疲劳，建议在夜间或低光环境下使用。")
        : QStringLiteral("白天模式保持界面清爽，适合办公和正常光照环境。"));

    m_strengthIconLabel->setPixmap(makeIcon(IconKind::Strength, 30));
    m_strengthValueLabel->setText(QStringLiteral("%1%").arg(m_controller.strength()));
    m_effectLabel->setText(effectText());

    m_toggleAction->setText(enabled ? QStringLiteral("关闭护眼") : QStringLiteral("开启护眼"));
    m_statusAction->setText(QStringLiteral("%1 | %2")
        .arg(enabled ? QStringLiteral("护眼已开启") : QStringLiteral("护眼已关闭"))
        .arg(enabled ? QStringLiteral("正在保护 %1 块显示器").arg(protectedCount)
                     : QStringLiteral("%1 块显示器未应用护眼").arg(screenTotal)));
    m_dayAction->setChecked(m_controller.mode() == ShieldMode::Day);
    m_nightAction->setChecked(m_controller.mode() == ShieldMode::Night);
    m_tray->setIcon(makeTrayIcon(enabled, m_controller.mode()));
    m_tray->setToolTip(QStringLiteral("WindowShield\n%1\n%2")
        .arg(enabled ? QStringLiteral("护眼已开启") : QStringLiteral("护眼已关闭"))
        .arg(enabled ? QStringLiteral("正在保护 %1 块显示器").arg(protectedCount)
                     : QStringLiteral("%1 块显示器未应用护眼").arg(screenTotal)));

    applyTheme();
    const QList<QWidget *> widgetsToPolish = {
        m_toggleButton,
        m_dayButton,
        m_nightButton,
        m_startupCheck,
        m_startMinimizedCheck
    };
    for (QWidget *widget : widgetsToPolish) {
        repolish(widget);
    }
}

void MainWindow::buildUi()
{
    setWindowTitle(QStringLiteral("WindowShield"));
    setMinimumSize(600, 652);
    resize(600, 652);

    auto *host = new QWidget(this);
    host->setObjectName("host");
    auto *hostLayout = new QVBoxLayout(host);
    hostLayout->setContentsMargins(0, 0, 0, 0);

    m_shell = new QFrame;
    m_shell->setObjectName("shell");
    auto *shadow = new QGraphicsDropShadowEffect(m_shell);
    shadow->setBlurRadius(34);
    shadow->setOffset(0, 16);
    shadow->setColor(QColor(0, 0, 0, 90));
    m_shell->setGraphicsEffect(shadow);
    hostLayout->addWidget(m_shell);

    auto *root = new QVBoxLayout(m_shell);
    root->setContentsMargins(22, 22, 22, 22);
    root->setSpacing(14);

    auto *titleRow = new QHBoxLayout;
    titleRow->setSpacing(12);
    m_appIconLabel = new QLabel;
    m_appIconLabel->setFixedSize(48, 48);
    m_appIconLabel->setPixmap(makeIcon(IconKind::AppShield, 48));
    auto *appName = new QLabel(QStringLiteral("WindowShield"));
    appName->setObjectName("appName");
    auto *caption = new QLabel(QStringLiteral("所有显示器同步护眼"));
    caption->setObjectName("caption");
    auto *titleText = new QVBoxLayout;
    titleText->setSpacing(1);
    titleText->addWidget(appName);
    titleText->addWidget(caption);

    auto *minimizeButton = makeWindowButton("-");
    auto *closeButton = makeWindowButton("x");
    closeButton->setObjectName("closeButton");
    connect(minimizeButton, &QPushButton::clicked, this, &QWidget::showMinimized);
    connect(closeButton, &QPushButton::clicked, this, &QWidget::close);

    titleRow->addWidget(m_appIconLabel);
    titleRow->addLayout(titleText);
    titleRow->addStretch(1);
    titleRow->addWidget(minimizeButton);
    titleRow->addWidget(closeButton);

    auto *statusPanel = makePanel(QStringLiteral("statusPanel"));
    statusPanel->setMinimumHeight(122);
    auto *statusLayout = new QHBoxLayout(statusPanel);
    statusLayout->setContentsMargins(20, 18, 22, 18);
    statusLayout->setSpacing(22);

    m_statusIconLabel = new QLabel;
    m_statusIconLabel->setFixedSize(104, 104);
    m_statusIconLabel->setAlignment(Qt::AlignCenter);

    auto *statusText = new QVBoxLayout;
    statusText->setSpacing(7);
    statusText->setContentsMargins(0, 0, 0, 0);
    m_titleLabel = new QLabel;
    m_titleLabel->setObjectName("statusTitle");
    m_screenLabel = new QLabel;
    m_screenLabel->setObjectName("statusSubtitle");
    statusText->addStretch(1);
    statusText->addWidget(m_titleLabel);
    statusText->addWidget(m_screenLabel);
    statusText->addStretch(1);

    m_toggleButton = new QPushButton;
    m_toggleButton->setObjectName("toggleButton");
    m_toggleButton->setFixedSize(104, 50);
    m_toggleButton->setCursor(Qt::PointingHandCursor);
    connect(m_toggleButton, &QPushButton::clicked, this, &MainWindow::toggleShield);

    statusLayout->addWidget(m_statusIconLabel);
    statusLayout->addLayout(statusText, 1);
    statusLayout->addWidget(m_toggleButton);

    auto *modePanel = makePanel(QStringLiteral("panel"));
    modePanel->setMinimumHeight(120);
    auto *modeRoot = new QHBoxLayout(modePanel);
    modeRoot->setContentsMargins(20, 18, 20, 18);
    modeRoot->setSpacing(16);

    m_modeIconLabel = new QLabel;
    m_modeIconLabel->setFixedSize(34, 34);
    m_modeIconLabel->setAlignment(Qt::AlignTop | Qt::AlignHCenter);

    auto *modeText = new QVBoxLayout;
    modeText->setSpacing(8);
    auto *modeLabel = new QLabel(QStringLiteral("显示模式"));
    modeLabel->setObjectName("sectionLabel");
    m_modeHintLabel = new QLabel;
    m_modeHintLabel->setObjectName("hintLabel");
    m_modeHintLabel->setWordWrap(true);
    modeText->addWidget(modeLabel);
    modeText->addWidget(m_modeHintLabel);
    modeText->addStretch(1);

    auto *modeButtons = new QHBoxLayout;
    modeButtons->setSpacing(8);
    m_dayButton = new QPushButton(QStringLiteral("白天"));
    m_nightButton = new QPushButton(QStringLiteral("夜间"));
    for (QPushButton *button : {m_dayButton, m_nightButton}) {
        button->setCheckable(true);
        button->setFixedSize(96, 50);
        button->setCursor(Qt::PointingHandCursor);
        button->setObjectName("modeButton");
    }
    connect(m_dayButton, &QPushButton::clicked, this, &MainWindow::setDayMode);
    connect(m_nightButton, &QPushButton::clicked, this, &MainWindow::setNightMode);
    modeButtons->addWidget(m_dayButton);
    modeButtons->addWidget(m_nightButton);

    modeRoot->addWidget(m_modeIconLabel, 0, Qt::AlignTop);
    modeRoot->addLayout(modeText, 1);
    modeRoot->addLayout(modeButtons);

    auto *strengthPanel = makePanel(QStringLiteral("panel"));
    strengthPanel->setMinimumHeight(150);
    auto *strengthRoot = new QVBoxLayout(strengthPanel);
    strengthRoot->setContentsMargins(20, 18, 20, 18);
    strengthRoot->setSpacing(12);

    auto *strengthHeader = new QHBoxLayout;
    strengthHeader->setSpacing(10);
    m_strengthIconLabel = new QLabel;
    m_strengthIconLabel->setFixedSize(34, 34);
    m_strengthIconLabel->setAlignment(Qt::AlignCenter);
    auto *strengthLabel = new QLabel(QStringLiteral("护眼强度"));
    strengthLabel->setObjectName("sectionLabel");
    m_strengthValueLabel = new QLabel;
    m_strengthValueLabel->setObjectName("valueLabel");
    strengthHeader->addWidget(m_strengthIconLabel);
    strengthHeader->addWidget(strengthLabel);
    strengthHeader->addStretch(1);
    strengthHeader->addWidget(m_strengthValueLabel);

    auto *sliderLayout = new QHBoxLayout;
    sliderLayout->setSpacing(10);
    auto *weakLabel = new QLabel(QStringLiteral("弱"));
    auto *strongLabel = new QLabel(QStringLiteral("强"));
    weakLabel->setObjectName("endpointLabel");
    strongLabel->setObjectName("endpointLabel");
    weakLabel->setFixedWidth(24);
    strongLabel->setFixedWidth(24);
    weakLabel->setAlignment(Qt::AlignCenter);
    strongLabel->setAlignment(Qt::AlignCenter);
    m_strengthSlider = new QSlider(Qt::Horizontal);
    m_strengthSlider->setRange(0, 100);
    m_strengthSlider->setSingleStep(5);
    m_strengthSlider->setPageStep(10);
    m_strengthSlider->setMinimumHeight(34);
    connect(m_strengthSlider, &QSlider::valueChanged, &m_controller, &EyeProtectionController::setStrength);
    connect(m_strengthSlider, &QSlider::sliderReleased, this, &MainWindow::saveSettings);
    sliderLayout->addWidget(weakLabel);
    sliderLayout->addWidget(m_strengthSlider, 1);
    sliderLayout->addWidget(strongLabel);

    m_effectLabel = new QLabel;
    m_effectLabel->setObjectName("hintLabel");
    m_effectLabel->setWordWrap(true);
    m_effectLabel->setMinimumHeight(26);

    strengthRoot->addLayout(strengthHeader);
    strengthRoot->addLayout(sliderLayout);
    strengthRoot->addWidget(m_effectLabel);

    auto *preferencePanel = makePanel(QStringLiteral("preferencePanel"));
    preferencePanel->setMinimumHeight(88);
    auto *preferenceLayout = new QHBoxLayout(preferencePanel);
    preferenceLayout->setContentsMargins(20, 16, 20, 16);
    preferenceLayout->setSpacing(22);

    auto *startupBlock = new QVBoxLayout;
    startupBlock->setSpacing(5);
    m_startupCheck = new QCheckBox(QStringLiteral("开机启动"));
    auto *startupHint = new QLabel(QStringLiteral("随系统启动自动运行"));
    startupHint->setObjectName("hintLabel");
    startupHint->setIndent(34);
    startupBlock->addWidget(m_startupCheck);
    startupBlock->addWidget(startupHint);

    auto *divider = new QFrame;
    divider->setObjectName("verticalDivider");
    divider->setFrameShape(QFrame::VLine);
    divider->setFrameShadow(QFrame::Plain);

    auto *trayBlock = new QVBoxLayout;
    trayBlock->setSpacing(5);
    m_startMinimizedCheck = new QCheckBox(QStringLiteral("启动后最小化到托盘"));
    auto *trayHint = new QLabel(QStringLiteral("减少干扰，安静运行"));
    trayHint->setObjectName("hintLabel");
    trayHint->setIndent(34);
    trayBlock->addWidget(m_startMinimizedCheck);
    trayBlock->addWidget(trayHint);

    connect(m_startupCheck, &QCheckBox::toggled, this, &MainWindow::setStartupEnabled);
    connect(m_startMinimizedCheck, &QCheckBox::toggled, this, &MainWindow::setStartMinimized);

    preferenceLayout->addLayout(startupBlock, 1);
    preferenceLayout->addWidget(divider);
    preferenceLayout->addLayout(trayBlock, 1);

    root->addLayout(titleRow);
    root->addWidget(statusPanel);
    root->addWidget(modePanel);
    root->addWidget(strengthPanel);
    root->addWidget(preferencePanel);
    root->addStretch(1);

    setCentralWidget(host);
}

void MainWindow::buildTray()
{
    m_tray = new QSystemTrayIcon(this);
    m_trayMenu = new QMenu(this);

    m_statusAction = new QAction(QStringLiteral("WindowShield"), this);
    m_statusAction->setEnabled(false);
    m_trayMenu->addAction(m_statusAction);
    m_trayMenu->addSeparator();

    m_toggleAction = m_trayMenu->addAction(QStringLiteral("关闭护眼"), this, &MainWindow::toggleShield);
    m_dayAction = m_trayMenu->addAction(QStringLiteral("白天模式"), this, &MainWindow::setDayMode);
    m_nightAction = m_trayMenu->addAction(QStringLiteral("夜间模式"), this, &MainWindow::setNightMode);
    m_dayAction->setCheckable(true);
    m_nightAction->setCheckable(true);
    m_trayMenu->addSeparator();

    m_trayMenu->addAction(QStringLiteral("打开 WindowShield"), this, [this]() {
        showNormal();
        activateWindow();
        raise();
    });
    m_trayMenu->addAction(QStringLiteral("退出"), this, [this]() {
        m_allowExit = true;
        saveSettings();
        qApp->quit();
    });

    m_tray->setContextMenu(m_trayMenu);
    connect(m_tray, &QSystemTrayIcon::activated, this, &MainWindow::handleTrayActivated);
    m_tray->show();
}

void MainWindow::applyTheme()
{
    const bool night = m_controller.mode() == ShieldMode::Night;
    setStyleSheet(night ? R"(
        QWidget#host {
            background: transparent;
            font-family: "Microsoft YaHei UI", "Segoe UI", sans-serif;
            font-size: 14px;
        }
        QFrame#shell {
            background: #07101D;
            border: 1px solid #102033;
            border-radius: 54px;
        }
        QFrame#statusPanel, QFrame#panel, QFrame#preferencePanel {
            background: #0D1828;
            border: 1px solid #1E314A;
            border-radius: 14px;
        }
        QFrame#verticalDivider {
            color: #1D2B40;
            background: #1D2B40;
            max-width: 1px;
        }
        QLabel {
            color: #F3F7FF;
        }
        QLabel#appName {
            color: #F5F8FF;
            font-size: 22px;
            font-weight: 800;
        }
        QLabel#caption {
            color: #8D9AAF;
            font-size: 16px;
        }
        QLabel#statusTitle {
            color: #F9FBFF;
            font-size: 30px;
            font-weight: 800;
        }
        QLabel#statusSubtitle {
            color: #93A0B6;
            font-size: 18px;
        }
        QLabel#sectionLabel {
            color: #F2F6FF;
            font-size: 18px;
            font-weight: 800;
        }
        QLabel#hintLabel {
            color: #8F9DB3;
            font-size: 15px;
            line-height: 1.35;
        }
        QLabel#endpointLabel {
            color: #7E8BA0;
            font-size: 15px;
        }
        QLabel#valueLabel {
            color: #2E83FF;
            font-size: 24px;
            font-weight: 800;
        }
        QPushButton {
            border: 1px solid #263952;
            border-radius: 10px;
            background: #101C2D;
            color: #D9E3F5;
            padding: 7px 12px;
            font-size: 16px;
            font-weight: 700;
        }
        QPushButton:hover {
            background: #14243A;
        }
        QPushButton#windowButton, QPushButton#closeButton {
            border: none;
            background: transparent;
            color: #9CA8BC;
            font-size: 22px;
            font-weight: 700;
            padding: 0;
        }
        QPushButton#windowButton:hover {
            background: #102036;
        }
        QPushButton#closeButton:hover {
            background: #321824;
            color: #FCA5A5;
        }
        QPushButton#toggleButton[enabledState="true"] {
            background: #2174F4;
            border-color: #2E83FF;
            color: #FFFFFF;
        }
        QPushButton#toggleButton[enabledState="false"] {
            background: #0D1828;
            border-color: #2B3D55;
            color: #DDE6F5;
        }
        QPushButton#modeButton {
            background: #0F1A2A;
            border-color: #273A53;
            color: #9AA8BE;
        }
        QPushButton#modeButton:checked {
            background: #123B78;
            border-color: #2E83FF;
            color: #EAF3FF;
        }
        QSlider::groove:horizontal {
            height: 7px;
            background: #293952;
            border-radius: 3px;
        }
        QSlider::sub-page:horizontal {
            background: #2E83FF;
            border-radius: 3px;
        }
        QSlider::handle:horizontal {
            width: 18px;
            height: 18px;
            margin: -6px 0;
            border-radius: 9px;
            background: #10243E;
            border: 2px solid #2E83FF;
        }
        QCheckBox {
            color: #DCE6F6;
            font-size: 16px;
            spacing: 12px;
        }
        QCheckBox::indicator {
            width: 22px;
            height: 22px;
            border-radius: 5px;
            border: 1px solid #3A4D67;
            background: #0E1A2B;
        }
        QCheckBox::indicator:checked {
            background: #1F7BF2;
            border-color: #2E83FF;
            image: none;
        }
    )" : R"(
        QWidget#host {
            background: transparent;
            font-family: "Microsoft YaHei UI", "Segoe UI", sans-serif;
            font-size: 14px;
        }
        QFrame#shell {
            background: #F8FBFF;
            border: 1px solid #D8E4F4;
            border-radius: 54px;
        }
        QFrame#statusPanel, QFrame#panel, QFrame#preferencePanel {
            background: #FFFFFF;
            border: 1px solid #DCE7F5;
            border-radius: 14px;
        }
        QFrame#verticalDivider {
            color: #E1E8F2;
            background: #E1E8F2;
            max-width: 1px;
        }
        QLabel {
            color: #142033;
        }
        QLabel#appName {
            color: #142033;
            font-size: 22px;
            font-weight: 800;
        }
        QLabel#caption {
            color: #65758B;
            font-size: 16px;
        }
        QLabel#statusTitle {
            color: #0F172A;
            font-size: 30px;
            font-weight: 800;
        }
        QLabel#statusSubtitle {
            color: #64748B;
            font-size: 18px;
        }
        QLabel#sectionLabel {
            color: #172033;
            font-size: 18px;
            font-weight: 800;
        }
        QLabel#hintLabel {
            color: #667085;
            font-size: 15px;
            line-height: 1.35;
        }
        QLabel#endpointLabel {
            color: #778397;
            font-size: 15px;
        }
        QLabel#valueLabel {
            color: #2174F4;
            font-size: 24px;
            font-weight: 800;
        }
        QPushButton {
            border: 1px solid #D7E0EC;
            border-radius: 10px;
            background: #FFFFFF;
            color: #334155;
            padding: 7px 12px;
            font-size: 16px;
            font-weight: 700;
        }
        QPushButton:hover {
            background: #F2F6FC;
        }
        QPushButton#windowButton, QPushButton#closeButton {
            border: none;
            background: transparent;
            color: #64748B;
            font-size: 22px;
            font-weight: 700;
            padding: 0;
        }
        QPushButton#windowButton:hover {
            background: #EAF1FA;
        }
        QPushButton#closeButton:hover {
            background: #FEE2E2;
            color: #B91C1C;
        }
        QPushButton#toggleButton[enabledState="true"] {
            background: #2174F4;
            border-color: #2174F4;
            color: #FFFFFF;
        }
        QPushButton#toggleButton[enabledState="false"] {
            background: #FFFFFF;
            border-color: #C9D5E5;
            color: #334155;
        }
        QPushButton#modeButton {
            background: #FFFFFF;
            border-color: #D8E1EC;
            color: #667085;
        }
        QPushButton#modeButton:checked {
            background: #EAF3FF;
            border-color: #2174F4;
            color: #2174F4;
        }
        QSlider::groove:horizontal {
            height: 7px;
            background: #D8E0EA;
            border-radius: 3px;
        }
        QSlider::sub-page:horizontal {
            background: #2174F4;
            border-radius: 3px;
        }
        QSlider::handle:horizontal {
            width: 18px;
            height: 18px;
            margin: -6px 0;
            border-radius: 9px;
            background: #FFFFFF;
            border: 2px solid #2174F4;
        }
        QCheckBox {
            color: #334155;
            font-size: 16px;
            spacing: 12px;
        }
        QCheckBox::indicator {
            width: 22px;
            height: 22px;
            border-radius: 5px;
            border: 1px solid #C8D3E1;
            background: #FFFFFF;
        }
        QCheckBox::indicator:checked {
            background: #2174F4;
            border-color: #2174F4;
            image: none;
        }
    )");
}

void MainWindow::loadSettings()
{
    m_controller.setEnabled(m_settings.value("enabled", true).toBool());
    m_controller.setMode(m_settings.value("mode", "night").toString() == "night"
        ? ShieldMode::Night
        : ShieldMode::Day);
    m_controller.setStrength(m_settings.value("strength", 0).toInt());
    m_strengthSlider->setValue(m_controller.strength());

    m_startupCheck->blockSignals(true);
    m_startupCheck->setChecked(StartupManager::isEnabled());
    m_startupCheck->blockSignals(false);

    m_startMinimizedCheck->setChecked(m_settings.value("startMinimized", true).toBool());
}

void MainWindow::saveSettings()
{
    m_settings.setValue("enabled", m_controller.enabled());
    m_settings.setValue("mode", m_controller.mode() == ShieldMode::Night ? "night" : "day");
    m_settings.setValue("strength", m_controller.strength());
    m_settings.setValue("startMinimized", m_startMinimizedCheck->isChecked());
}

QString MainWindow::effectText() const
{
    const int strength = m_controller.strength();
    if (!m_controller.enabled()) {
        return QStringLiteral("护眼已关闭，当前设置会保留");
    }
    if (strength < 35) {
        return QStringLiteral("轻微降低蓝光，基本不影响颜色");
    }
    if (strength < 70) {
        return QStringLiteral("屏幕略暖，适合长时间工作");
    }
    return QStringLiteral("明显偏暖，降低屏幕刺激");
}

QString MainWindow::modeName() const
{
    return m_controller.mode() == ShieldMode::Night
        ? QStringLiteral("夜间")
        : QStringLiteral("白天");
}
