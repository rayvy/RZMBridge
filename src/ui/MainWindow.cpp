#include "MainWindow.hpp"

#include "../app/AppConfig.hpp"
#include "../bridge/BridgeServer.hpp"

#include <QApplication>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QPushButton>
#include <QTextEdit>
#include <QVBoxLayout>
#include <QWidget>

MainWindow::MainWindow(BridgeServer* server, const AppConfig& config, QWidget* parent)
    : QMainWindow(parent)
    , m_server(server)
{
    setWindowTitle(QStringLiteral("qt_editor bridge"));
    resize(900, 600);
    buildUi();
    bindServer(server);

    appendLog(QStringLiteral("Configured endpoint: %1:%2").arg(config.host).arg(config.port));
    updateStatusText();
}

void MainWindow::buildUi()
{
    auto* central = new QWidget(this);
    auto* layout = new QVBoxLayout(central);

    m_statusLabel = new QLabel(central);
    m_log = new QTextEdit(central);
    m_log->setReadOnly(true);

    auto* clearButton = new QPushButton(QStringLiteral("Clear log"), central);
    auto* pingButton = new QPushButton(QStringLiteral("Send signal to Blender"), central);
    connect(clearButton, &QPushButton::clicked, m_log, &QTextEdit::clear);
    connect(pingButton, &QPushButton::clicked, this, [this]() {
        if (!m_server) {
            appendLog(QStringLiteral("Server is not available."));
            return;
        }

        QJsonObject object;
        object.insert(QStringLiteral("type"), QStringLiteral("signal"));
        object.insert(QStringLiteral("message"), QStringLiteral("Signal from qt_editor_bridge"));
        m_server->broadcast(object);
        appendLog(QStringLiteral("Signal sent to connected Blender clients."));
    });

    layout->addWidget(m_statusLabel);
    layout->addWidget(clearButton);
    layout->addWidget(pingButton);
    layout->addWidget(m_log, 1);

    setCentralWidget(central);
}

void MainWindow::bindServer(BridgeServer* server)
{
    if (!server) {
        return;
    }

    connect(server, &BridgeServer::logMessage, this, &MainWindow::appendLog);
    connect(server, &BridgeServer::clientConnected, this, [this](const QString& peer) {
        appendLog(QStringLiteral("Connected: %1").arg(peer));
        updateStatusText();
    });
    connect(server, &BridgeServer::clientDisconnected, this, [this](const QString& peer) {
        appendLog(QStringLiteral("Disconnected: %1").arg(peer));
        updateStatusText();
    });
    connect(server, &BridgeServer::started, this, [this](const QString& endpoint) {
        appendLog(QStringLiteral("Started: %1").arg(endpoint));
        updateStatusText();
    });
    connect(server, &BridgeServer::messageReceived, this, [this](const QJsonObject& object) {
        appendLog(QStringLiteral("Message: %1").arg(QString::fromUtf8(QJsonDocument(object).toJson(QJsonDocument::Compact))));
    });
}

void MainWindow::updateStatusText()
{
    if (!m_statusLabel) {
        return;
    }

    const QString status = (m_server && m_server->isRunning())
        ? QStringLiteral("Server running at %1").arg(m_server->endpoint())
        : QStringLiteral("Server stopped");
    m_statusLabel->setText(status);
}

void MainWindow::appendLog(const QString& message)
{
    if (m_log) {
        m_log->append(message);
    }
}
