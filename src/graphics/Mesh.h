#pragma once
#include "Common.h"
#include "graphics/VulkanContext.h"
#include "graphics/Vertex.h"

class Mesh
{
  public:
	Mesh(VulkanContext &context, const std::vector<Vertex> &vertices, const std::vector<uint32_t> &indices);
	static Mesh createTriangle(VulkanContext &context);
	static Mesh createQuad(VulkanContext &context);
	static Mesh createCube(VulkanContext &context);
	static Mesh loadModel(VulkanContext &context, const std::string &path);
	void draw(vk::raii::CommandBuffer &commandBuffer) const;

  private:
	std::vector<Vertex>    vertices;
	std::vector<uint32_t>  indices;
	vk::raii::Buffer       vertexBuffer       = nullptr;
	vk::raii::DeviceMemory vertexBufferMemory = nullptr;
	vk::raii::Buffer       indexBuffer        = nullptr;
	vk::raii::DeviceMemory indexBufferMemory  = nullptr;
	uint32_t               indexCount         = 0;
};