#pragma once

#include <QMainWindow>

class BridgeServer;
struct AppConfig;
class QTextEdit;
class QLabel;
class GpuSceneWidget;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(BridgeServer* server, const AppConfig& config, QWidget* parent = nullptr);

    void appendLog(const QString& message);

private:
    void buildUi();
    void bindServer(BridgeServer* server);
    void updateStatusText();
    void updateSceneStats(int particleCount, float fps);

    BridgeServer* m_server = nullptr;
    QLabel* m_statusLabel = nullptr;
    QLabel* m_fpsLabel = nullptr;
    GpuSceneWidget* m_scene = nullptr;
    QTextEdit* m_log = nullptr;
};
