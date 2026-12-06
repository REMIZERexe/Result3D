#pragma once
#include "Common.h"
#include "graphics/VulkanContext.h"

class Texture
{
  public:
	Texture(VulkanContext &ctx, const std::string &path);

	// order is deliberate: destroyed in reverse (sampler, view, memory, image)
	vk::raii::Image        image       = nullptr;   // was textureImage
	vk::raii::DeviceMemory imageMemory = nullptr;   // was textureImageMemory
	vk::raii::ImageView    imageView   = nullptr;   // was textureImageView
	vk::raii::Sampler      sampler     = nullptr;   // was textureSampler

  private:
	VulkanContext &context;
	void createTextureImage(const std::string &path);
	void createTextureImageView();
	void createTextureSampler();
	void transitionImageLayout(vk::raii::CommandBuffer &commandBuffer, const vk::raii::Image &image, vk::ImageLayout oldLayout, vk::ImageLayout newLayout);
	void copyBufferToImage(vk::raii::CommandBuffer &commandBuffer, const vk::raii::Buffer &buffer, vk::raii::Image &image, uint32_t width, uint32_t height);
};