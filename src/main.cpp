#include "MainWindow.h"

#include <QApplication>
#include <QCommandLineParser>
#include <QFont>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setFont(QFont(QStringLiteral("Microsoft YaHei UI"), 9));
    QApplication::setApplicationName(QStringLiteral("WindowShield"));
    QApplication::setOrganizationName(QStringLiteral("WindowShield"));
    QApplication::setQuitOnLastWindowClosed(false);

    QCommandLineParser parser;
    parser.addHelpOption();
    QCommandLineOption minimizedOption(QStringLiteral("minimized"), QStringLiteral("Start minimized to tray."));
    parser.addOption(minimizedOption);
    parser.process(app);

    MainWindow window;
    if (!parser.isSet(minimizedOption)) {
        window.show();
    }

    return app.exec();
}
