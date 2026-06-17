#pragma once

#include <QString>

class QCommandLineParser;

struct AppConfig
{
    QString host = QStringLiteral("127.0.0.1");
    quint16 port = 39393;

    static AppConfig fromParser(const QCommandLineParser& parser);
};

