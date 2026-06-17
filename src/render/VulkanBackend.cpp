#include "VulkanBackend.hpp"

bool VulkanBackend::initialize()
{
    return true;
}

void VulkanBackend::resize(int, int)
{
}

void VulkanBackend::renderFrame()
{
}

QString VulkanBackend::name() const
{
    return QStringLiteral("Vulkan");
}

