#include "BridgeServer.hpp"

#include "JsonProtocol.hpp"

#include <QHostAddress>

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

    const QHostAddress address(host);
    if (!m_server.listen(address, port)) {
        emitLog(QStringLiteral("Server listen failed: %1").arg(m_server.errorString()));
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

void BridgeServer::emitLog(const QString& message)
{
    emit logMessage(message);
}
