#include "JsonProtocol.hpp"

#include <QJsonDocument>

QByteArray JsonProtocol::encode(const QJsonObject& object)
{
    QJsonDocument doc(object);
    return doc.toJson(QJsonDocument::Compact) + '\n';
}

bool JsonProtocol::decodeLine(const QByteArray& line, QJsonObject& outObject, QString& error)
{
    QJsonParseError parseError{};
    const QJsonDocument doc = QJsonDocument::fromJson(line, &parseError);
    if (parseError.error != QJsonParseError::NoError) {
        error = parseError.errorString();
        return false;
    }
    if (!doc.isObject()) {
        error = QStringLiteral("JSON value is not an object");
        return false;
    }

    outObject = doc.object();
    return true;
}

