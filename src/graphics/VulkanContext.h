#pragma once
#include "Common.h"
#include "core/Window.h"

class VulkanContext
{
  public:
	explicit VulkanContext(Window &window);

	vk::raii::Context                raiiContext;
	vk::raii::Instance               instance       = nullptr;
	vk::raii::DebugUtilsMessengerEXT debugMessenger = nullptr;
	vk::raii::SurfaceKHR             surface        = nullptr;
	vk::raii::PhysicalDevice         physicalDevice = nullptr;
	vk::raii::Device                 device         = nullptr;
	uint32_t                         queueIndex     = ~0;
	vk::raii::Queue                  queue          = nullptr;
	vk::raii::CommandPool            commandPool    = nullptr;
	vk::SampleCountFlagBits 		 msaaSamples    = vk::SampleCountFlagBits::e1;

	// helpers used by everything else
	uint32_t findMemoryType(uint32_t typeFilter, vk::MemoryPropertyFlags properties);
	vk::SampleCountFlagBits getMaxUsableSampleCount();
	std::pair<vk::raii::Buffer, vk::raii::DeviceMemory> createBuffer(vk::DeviceSize size, vk::BufferUsageFlags usage, vk::MemoryPropertyFlags properties);
	void copyBuffer(vk::raii::Buffer &srcBuffer, vk::raii::Buffer &dstBuffer, vk::DeviceSize size);
	std::pair<vk::raii::Image, vk::raii::DeviceMemory> createImage(uint32_t width, uint32_t height, uint32_t mipLevels, vk::SampleCountFlagBits numSamples, vk::Format format, vk::ImageTiling tiling, vk::ImageUsageFlags usage, vk::MemoryPropertyFlags properties);
	vk::raii::ImageView createImageView(vk::Image const &image, vk::Format format, vk::ImageAspectFlags aspectFlags = vk::ImageAspectFlagBits::eColor, uint32_t mipLevels = 1);
	vk::raii::CommandBuffer beginSingleTimeCommands();
	void                    endSingleTimeCommands(vk::raii::CommandBuffer &&commandBuffer);
	vk::Format findSupportedFormat(const std::vector<vk::Format> &candidates, vk::ImageTiling tiling, vk::FormatFeatureFlags features);

  private:
	std::vector<const char *> requiredDeviceExtension = {vk::KHRSwapchainExtensionName};

	void createInstance();
	void setupDebugMessenger();
	void createSurface(Window &window);
	bool isDeviceSuitable(vk::raii::PhysicalDevice const &physicalDevice);
	void pickPhysicalDevice();
	void createLogicalDevice();
	void createCommandPool();
};