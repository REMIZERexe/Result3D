#pragma once
#include "Common.h"
#include "graphics/VulkanContext.h"

class Texture
{
  public:
	Texture(VulkanContext &ctx, const std::string &path);

	vk::raii::Image         image       = nullptr;
	vk::raii::DeviceMemory  imageMemory = nullptr;
	vk::raii::ImageView     imageView   = nullptr;
	vk::raii::Sampler       sampler     = nullptr;
	uint32_t                mipLevels   = 0;
	vk::SampleCountFlagBits msaaSamples = vk::SampleCountFlagBits::e1;

  private:
	VulkanContext &context;
	void createTextureImage(const std::string &path);
	void createTextureImageView();
	void createTextureSampler();
	void transitionImageLayout(vk::raii::CommandBuffer &commandBuffer, const vk::raii::Image &image, vk::ImageLayout oldLayout, vk::ImageLayout newLayout, uint32_t mipLevels);
	void copyBufferToImage(vk::raii::CommandBuffer &commandBuffer, const vk::raii::Buffer &buffer, vk::raii::Image &image, uint32_t width, uint32_t height);
	void generateMipmaps(vk::raii::CommandBuffer &commandBuffer, vk::raii::Image &image, vk::Format imageFormat, int32_t texWidth, int32_t texHeight, uint32_t mipLevels);
};