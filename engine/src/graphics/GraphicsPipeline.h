#pragma once
#include "Common.h"
#include "graphics/VulkanContext.h"
#include "graphics/Vertex.h"

class GraphicsPipeline
{
  public:
	GraphicsPipeline(VulkanContext &ctx, vk::Format colorFormat, vk::Format depthFormat);

	vk::raii::DescriptorSetLayout descriptorSetLayout = nullptr;
	vk::raii::DescriptorSetLayout materialSetLayout = nullptr;
	vk::raii::PipelineLayout      layout              = nullptr;
	vk::raii::Pipeline            handle              = nullptr;

  private:
	VulkanContext &context;
	void createDescriptorSetLayout();
	void createGraphicsPipeline(vk::Format colorFormat, vk::Format depthFormat);
	[[nodiscard]] vk::raii::ShaderModule createShaderModule(const std::vector<char> &code) const;
	static std::vector<char> readFile(const std::string &filename);
};