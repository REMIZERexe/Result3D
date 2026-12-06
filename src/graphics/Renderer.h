#pragma once
#include "Common.h"
#include "core/Window.h"
#include "graphics/VulkanContext.h"
#include "graphics/Swapchain.h"
#include "graphics/GraphicsPipeline.h"
#include "graphics/Texture.h"
#include "graphics/Mesh.h"

struct UniformBufferObject      // cut from the old file, paste here
{
	glm::mat4 model;
	glm::mat4 view;
	glm::mat4 proj;
};

class Renderer
{
  public:
	Renderer(VulkanContext &ctx, Window &win);
	void drawFrame();

  private:
	VulkanContext &context;
	Window        &window;

	// ORDER MATTERS: constructed top to bottom, destroyed bottom to top
	Swapchain        swapchain;
	GraphicsPipeline graphicsPipeline;
	Texture          texture;
	Mesh             mesh;

	std::vector<vk::raii::Buffer>       uniformBuffers;
	std::vector<vk::raii::DeviceMemory> uniformBuffersMemory;
	std::vector<void *>                 uniformBuffersMapped;

	vk::raii::DescriptorPool             descriptorPool = nullptr;
	std::vector<vk::raii::DescriptorSet> descriptorSets;
	std::vector<vk::raii::CommandBuffer> commandBuffers;

	std::vector<vk::raii::Semaphore> presentCompleteSemaphores;
	std::vector<vk::raii::Semaphore> renderFinishedSemaphores;
	std::vector<vk::raii::Fence>     inFlightFences;
	uint32_t                         frameIndex = 0;

	void createUniformBuffers();
	void createDescriptorPool();
	void createDescriptorSets();
	void createCommandBuffers();
	void createSyncObjects();
	void updateUniformBuffer(uint32_t currentImage);
	void recordCommandBuffer(uint32_t imageIndex);
	void transition_image_layout(vk::Image image, vk::ImageLayout old_layout, vk::ImageLayout new_layout,
	                             vk::AccessFlags2 src_access_mask, vk::AccessFlags2 dst_access_mask,
	                             vk::PipelineStageFlags2 src_stage_mask, vk::PipelineStageFlags2 dst_stage_mask, vk::ImageAspectFlags aspectMask);
};