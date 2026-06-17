#pragma once

#include <QString>

class QSize;

class RenderBackend
{
public:
    virtual ~RenderBackend() = default;

    virtual bool initialize() = 0;
    virtual void resize(int width, int height) = 0;
    virtual void renderFrame() = 0;
    virtual QString name() const = 0;
};

