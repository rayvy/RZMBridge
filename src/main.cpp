#include <QApplication>
#include <QCommandLineParser>
#include <QCommandLineOption>

#include "app/AppConfig.hpp"
#include "bridge/BridgeServer.hpp"
#include "ui/MainWindow.hpp"

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);
    QApplication::setApplicationName("qt_editor_bridge");
    QApplication::setOrganizationName("Rayvy");

    QCommandLineParser parser;
    parser.setApplicationDescription("Standalone bridge for qt_editor");
    parser.addHelpOption();

    QCommandLineOption portOption(QStringList() << "p" << "port", "Listen port.", "port", "39393");
    QCommandLineOption hostOption(QStringList() << "h" << "host", "Listen host.", "host", "127.0.0.1");
    parser.addOption(portOption);
    parser.addOption(hostOption);
    parser.process(app);

    const AppConfig config = AppConfig::fromParser(parser);

    BridgeServer server;
    MainWindow window(&server, config);

    window.show();
    if (!server.start(config.host, config.port)) {
        window.appendLog(QStringLiteral("Failed to start bridge server."));
    } else {
        window.appendLog(QStringLiteral("Bridge server started."));
    }

    return app.exec();
}
