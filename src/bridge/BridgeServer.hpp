#pragma once

#include <QObject>
#include <QTcpServer>
#include <QTcpSocket>
#include <QVector>
#include <QJsonObject>

class BridgeServer : public QObject
{
    Q_OBJECT

public:
    explicit BridgeServer(QObject* parent = nullptr);

    bool start(const QString& host, quint16 port);
    void stop();
    bool isRunning() const;
    QString endpoint() const;
    void broadcast(const QJsonObject& object);

signals:
    void logMessage(const QString& message);
    void started(const QString& endpoint);
    void messageReceived(const QJsonObject& object);
    void clientConnected(const QString& peerName);
    void clientDisconnected(const QString& peerName);

private slots:
    void onNewConnection();
    void onReadyRead();
    void onDisconnected();

private:
    void attachSocket(QTcpSocket* socket);
    void sendJson(QTcpSocket* socket, const QJsonObject& object);
    void emitLog(const QString& message);

    QTcpServer m_server;
    QVector<QTcpSocket*> m_clients;
    QString m_host;
    quint16 m_port = 0;
};
