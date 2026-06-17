#include "AppConfig.hpp"

#include <QCommandLineParser>

AppConfig AppConfig::fromParser(const QCommandLineParser& parser)
{
    AppConfig config;
    config.host = parser.value(QStringLiteral("host"));
    config.port = parser.value(QStringLiteral("port")).toUShort();
    return config;
}

