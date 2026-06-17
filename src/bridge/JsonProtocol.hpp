#pragma once

#include <QByteArray>
#include <QJsonObject>
#include <QString>

namespace JsonProtocol
{
    QByteArray encode(const QJsonObject& object);
    bool decodeLine(const QByteArray& line, QJsonObject& outObject, QString& error);
}

