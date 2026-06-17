#pragma once

#include <QElapsedTimer>
#include <QOpenGLBuffer>
#include <QOpenGLFunctions_3_3_Core>
#include <QOpenGLShaderProgram>
#include <QOpenGLVertexArrayObject>
#include <QOpenGLWidget>
#include <QRandomGenerator>
#include <QTimer>
#include <QVector2D>
#include <QVector4D>
#include <vector>

class GpuSceneWidget : public QOpenGLWidget, protected QOpenGLFunctions_3_3_Core
{
    Q_OBJECT

public:
    explicit GpuSceneWidget(QWidget* parent = nullptr);

    float fps() const;

signals:
    void fpsChanged(float fps);
    void sceneStatsChanged(int particleCount, float fps);

protected:
    void initializeGL() override;
    void resizeGL(int w, int h) override;
    void paintGL() override;

private slots:
    void tick();

private:
    struct Particle
    {
        QVector2D pos;
        QVector2D vel;
        QVector2D size;
        QVector4D color;
        float phase = 0.0f;
    };

    struct InstanceData
    {
        float x;
        float y;
        float w;
        float h;
        float r;
        float g;
        float b;
        float a;
    };

    void initParticles();
    void updateParticles(float dt);
    void uploadInstances();
    void updateFpsMeter();
    QColor makeRandomColor(float alpha) const;

    QTimer m_timer;
    QElapsedTimer m_clock;
    QElapsedTimer m_fpsClock;
    float m_fps = 0.0f;
    int m_frameCounter = 0;
    int m_particleCount = 320;
    QSize m_viewportSize;

    std::vector<Particle> m_particles;
    std::vector<InstanceData> m_instances;

    QOpenGLShaderProgram m_program;
    QOpenGLBuffer m_vbo{QOpenGLBuffer::VertexBuffer};
    QOpenGLBuffer m_instanceVbo{QOpenGLBuffer::VertexBuffer};
    QOpenGLVertexArrayObject m_vao;

    GLint m_uViewport = -1;
    GLint m_uTime = -1;
};

