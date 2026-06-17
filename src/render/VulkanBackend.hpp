#pragma once

#include "RenderBackend.hpp"

class VulkanBackend final : public RenderBackend
{
public:
    bool initialize() override;
    void resize(int width, int height) override;
    void renderFrame() override;
    QString name() const override;
};

