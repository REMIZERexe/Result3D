#pragma once
#include "Common.h"
#include "graphics/VulkanContext.h"
#include "graphics/Vertex.h"

class Mesh
{
  public:
	Mesh(VulkanContext &context, const std::vector<Vertex> &vertices, const std::vector<uint16_t> &indices);
	static Mesh createQuad(VulkanContext &context);
	void draw(vk::raii::CommandBuffer &commandBuffer) const;

  private:
	vk::raii::Buffer       vertexBuffer       = nullptr;
	vk::raii::DeviceMemory vertexBufferMemory = nullptr;
	vk::raii::Buffer       indexBuffer        = nullptr;
	vk::raii::DeviceMemory indexBufferMemory  = nullptr;
	uint32_t               indexCount         = 0;
};