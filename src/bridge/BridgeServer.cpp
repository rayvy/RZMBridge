#include "BridgeServer.hpp"

#include "JsonProtocol.hpp"

#include <QHostAddress>
#include <QJsonValue>
#include <QMessageBox>

BridgeServer::BridgeServer(QObject* parent)
    : QObject(parent)
{
    connect(&m_server, &QTcpServer::newConnection, this, &BridgeServer::onNewConnection);
}

bool BridgeServer::start(const QString& host, quint16 port)
{
    stop();

    m_host = host;
    m_port = port;

    QHostAddress address = QHostAddress::AnyIPv4;
    if (host.trimmed() == QStringLiteral("::1")) {
        address = QHostAddress::LocalHostIPv6;
    }

    if (!m_server.listen(address, port)) {
        const QString error = QStringLiteral("Server listen failed: %1").arg(m_server.errorString());
        emitLog(error);
        QMessageBox::critical(nullptr, QStringLiteral("qt_editor_bridge"), error);
        return false;
    }

    emitLog(QStringLiteral("Listening on %1:%2").arg(host).arg(port));
    emit started(endpoint());
    return true;
}

void BridgeServer::stop()
{
    for (QTcpSocket* socket : m_clients) {
        if (socket) {
            socket->disconnect(this);
            socket->close();
            socket->deleteLater();
        }
    }
    m_clients.clear();

    if (m_server.isListening()) {
        m_server.close();
    }
}

bool BridgeServer::isRunning() const
{
    return m_server.isListening();
}

QString BridgeServer::endpoint() const
{
    return QStringLiteral("%1:%2").arg(m_host).arg(m_port);
}

void BridgeServer::onNewConnection()
{
    while (QTcpSocket* socket = m_server.nextPendingConnection()) {
        attachSocket(socket);
    }
}

void BridgeServer::onReadyRead()
{
    auto* socket = qobject_cast<QTcpSocket*>(sender());
    if (!socket) {
        return;
    }

    while (socket->canReadLine()) {
        const QByteArray line = socket->readLine().trimmed();
        if (line.isEmpty()) {
            continue;
        }

        QJsonObject object;
        QString error;
        if (!JsonProtocol::decodeLine(line, object, error)) {
            emitLog(QStringLiteral("Invalid JSON: %1").arg(error));
            continue;
        }

        emit messageReceived(object);

        const QString type = object.value(QStringLiteral("type")).toString();
        if (type == QStringLiteral("handshake")) {
            QJsonObject ack;
            ack.insert(QStringLiteral("type"), QStringLiteral("handshake_ack"));
            ack.insert(QStringLiteral("message"), QStringLiteral("bridge online"));
            sendJson(socket, ack);
        }
    }
}

void BridgeServer::onDisconnected()
{
    auto* socket = qobject_cast<QTcpSocket*>(sender());
    if (!socket) {
        return;
    }

    const QString peer = socket->peerAddress().toString();
    m_clients.removeAll(socket);
    emit clientDisconnected(peer);
    emitLog(QStringLiteral("Client disconnected: %1").arg(peer));
    socket->deleteLater();
}

void BridgeServer::attachSocket(QTcpSocket* socket)
{
    m_clients.push_back(socket);
    connect(socket, &QTcpSocket::readyRead, this, &BridgeServer::onReadyRead);
    connect(socket, &QTcpSocket::disconnected, this, &BridgeServer::onDisconnected);

    const QString peer = socket->peerAddress().toString();
    emit clientConnected(peer);
    emitLog(QStringLiteral("Client connected: %1").arg(peer));
}

void BridgeServer::broadcast(const QJsonObject& object)
{
    for (QTcpSocket* socket : m_clients) {
        if (socket && socket->state() == QAbstractSocket::ConnectedState) {
            sendJson(socket, object);
        }
    }
}

void BridgeServer::sendJson(QTcpSocket* socket, const QJsonObject& object)
{
    if (!socket || socket->state() != QAbstractSocket::ConnectedState) {
        return;
    }

    const QByteArray payload = JsonProtocol::encode(object);
    socket->write(payload);
    socket->flush();
}

void BridgeServer::emitLog(const QString& message)
{
    emit logMessage(message);
}
