#include "GpuSceneWidget.hpp"

#include <QColor>
#include <QDateTime>
#include <QDebug>
#include <QMatrix4x4>
#include <QPainter>
#include <QRandomGenerator64>

namespace
{
    constexpr int kQuadVertexCount = 6;

    const float kQuadVertices[] = {
        -0.5f, -0.5f,
         0.5f, -0.5f,
         0.5f,  0.5f,
        -0.5f, -0.5f,
         0.5f,  0.5f,
        -0.5f,  0.5f
    };

    float randomRange(float min, float max)
    {
        const double t = QRandomGenerator::global()->generateDouble();
        return min + float((max - min) * t);
    }
}

GpuSceneWidget::GpuSceneWidget(QWidget* parent)
    : QOpenGLWidget(parent)
{
    setMinimumHeight(360);
    setAutoFillBackground(false);
    connect(&m_timer, &QTimer::timeout, this, &GpuSceneWidget::tick);
    m_timer.setInterval(16);
    m_timer.start();
    m_clock.start();
    m_fpsClock.start();
}

float GpuSceneWidget::fps() const
{
    return m_fps;
}

void GpuSceneWidget::initializeGL()
{
    initializeOpenGLFunctions();

    glDisable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    m_program.addShaderFromSourceCode(QOpenGLShader::Vertex, R"(
        #version 330 core
        layout(location = 0) in vec2 aVertex;
        layout(location = 1) in vec4 iRect;
        layout(location = 2) in vec4 iColor;

        uniform vec2 uViewport;
        uniform float uTime;

        out vec4 vColor;
        out vec2 vLocal;

        void main() {
            vec2 world = iRect.xy + aVertex * iRect.zw;
            vec2 ndc = vec2(
                (world.x / uViewport.x) * 2.0 - 1.0,
                1.0 - (world.y / uViewport.y) * 2.0
            );
            gl_Position = vec4(ndc, 0.0, 1.0);
            vColor = iColor;
            vLocal = aVertex;
        }
    )");

    m_program.addShaderFromSourceCode(QOpenGLShader::Fragment, R"(
        #version 330 core
        in vec4 vColor;
        in vec2 vLocal;
        out vec4 fragColor;

        void main() {
            vec2 p = abs(vLocal);
            float edge = 1.0 - smoothstep(0.84, 1.0, max(p.x, p.y));
            float core = 1.0 - smoothstep(0.0, 0.85, length(vLocal));
            float alpha = vColor.a * clamp(edge * 0.65 + core * 0.35, 0.0, 1.0);
            fragColor = vec4(vColor.rgb, alpha);
        }
    )");

    m_program.link();
    m_uViewport = m_program.uniformLocation("uViewport");
    m_uTime = m_program.uniformLocation("uTime");

    m_vao.create();
    QOpenGLVertexArrayObject::Binder vaoBinder(&m_vao);

    m_vbo.create();
    m_vbo.bind();
    m_vbo.setUsagePattern(QOpenGLBuffer::StaticDraw);
    m_vbo.allocate(kQuadVertices, sizeof(kQuadVertices));

    m_instanceVbo.create();
    m_instanceVbo.bind();
    m_instanceVbo.setUsagePattern(QOpenGLBuffer::DynamicDraw);
    m_instanceVbo.allocate(nullptr, 0);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), reinterpret_cast<void*>(0));

    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, sizeof(InstanceData), reinterpret_cast<void*>(0));
    glVertexAttribDivisor(1, 1);

    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, sizeof(InstanceData), reinterpret_cast<void*>(4 * sizeof(float)));
    glVertexAttribDivisor(2, 1);

    initParticles();
}

void GpuSceneWidget::resizeGL(int w, int h)
{
    m_viewportSize = QSize(w, h);
    glViewport(0, 0, w, h);
}

void GpuSceneWidget::paintGL()
{
    glClearColor(0.05f, 0.06f, 0.09f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    if (!m_program.isLinked() || m_instances.empty()) {
        return;
    }

    uploadInstances();

    QOpenGLVertexArrayObject::Binder vaoBinder(&m_vao);
    m_program.bind();
    m_program.setUniformValue(m_uViewport, QVector2D(float(width()), float(height())));
    m_program.setUniformValue(m_uTime, float(m_clock.elapsed()) / 1000.0f);

    m_instanceVbo.bind();
    m_instanceVbo.allocate(m_instances.data(), int(m_instances.size() * sizeof(InstanceData)));

    glDrawArraysInstanced(GL_TRIANGLES, 0, kQuadVertexCount, GLsizei(m_instances.size()));
    m_program.release();

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setPen(Qt::white);
    painter.drawText(16, 26, QStringLiteral("GPU scene | FPS: %1 | Particles: %2").arg(m_fps, 0, 'f', 1).arg(m_particleCount));
    painter.setPen(QColor(220, 220, 220, 180));
    painter.drawText(16, 48, QStringLiteral("QOpenGLWidget + C++ rendering pipeline"));
}

void GpuSceneWidget::tick()
{
    const float dt = 0.016f;
    updateParticles(dt);
    updateFpsMeter();
    update();
}

void GpuSceneWidget::initParticles()
{
    m_particles.clear();
    m_instances.clear();
    m_particles.reserve(m_particleCount);
    m_instances.reserve(m_particleCount);

    const float w = float(qMax(width(), 1));
    const float h = float(qMax(height(), 1));

    for (int i = 0; i < m_particleCount; ++i) {
        Particle p;
        p.pos = QVector2D(
            randomRange(0.0f, w),
            randomRange(0.0f, h)
        );
        p.vel = QVector2D(
            randomRange(-120.0f, 120.0f),
            randomRange(-90.0f, 90.0f)
        );
        p.size = QVector2D(
            randomRange(40.0f, 140.0f),
            randomRange(24.0f, 100.0f)
        );
        p.color = QVector4D(
            randomRange(0.2f, 1.0f),
            randomRange(0.2f, 1.0f),
            randomRange(0.2f, 1.0f),
            randomRange(0.18f, 0.55f)
        );
        p.phase = randomRange(0.0f, 6.28f);
        m_particles.push_back(p);
        m_instances.push_back({p.pos.x(), p.pos.y(), p.size.x(), p.size.y(), p.color.x(), p.color.y(), p.color.z(), p.color.w()});
    }
}

void GpuSceneWidget::updateParticles(float dt)
{
    const float w = float(qMax(width(), 1));
    const float h = float(qMax(height(), 1));
    const float t = float(m_clock.elapsed()) / 1000.0f;

    for (std::size_t i = 0; i < m_particles.size(); ++i) {
        Particle& p = m_particles[i];
        p.pos += p.vel * dt;
        p.pos.setX(p.pos.x() + std::sin(t + p.phase) * 0.35f);
        p.pos.setY(p.pos.y() + std::cos(t * 1.3f + p.phase) * 0.25f);

        if (p.pos.x() < -p.size.x()) p.pos.setX(w + p.size.x());
        if (p.pos.x() > w + p.size.x()) p.pos.setX(-p.size.x());
        if (p.pos.y() < -p.size.y()) p.pos.setY(h + p.size.y());
        if (p.pos.y() > h + p.size.y()) p.pos.setY(-p.size.y());

        m_instances[i] = {p.pos.x(), p.pos.y(), p.size.x(), p.size.y(), p.color.x(), p.color.y(), p.color.z(), p.color.w()};
    }
}

void GpuSceneWidget::uploadInstances()
{
    if (m_instances.empty()) {
        return;
    }
}

void GpuSceneWidget::updateFpsMeter()
{
    ++m_frameCounter;
    const qint64 elapsed = m_fpsClock.elapsed();
    if (elapsed < 500) {
        return;
    }

    m_fps = float(m_frameCounter) * 1000.0f / float(elapsed);
    m_frameCounter = 0;
    m_fpsClock.restart();
    emit fpsChanged(m_fps);
    emit sceneStatsChanged(m_particleCount, m_fps);
}

QColor GpuSceneWidget::makeRandomColor(float alpha) const
{
    return QColor::fromRgbF(
        randomRange(0.2f, 1.0f),
        randomRange(0.2f, 1.0f),
        randomRange(0.2f, 1.0f),
        alpha
    );
}
