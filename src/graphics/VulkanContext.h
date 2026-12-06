#pragma once
#include "Common.h"
#include "core/Window.h"

class VulkanContext
{
  public:
	explicit VulkanContext(Window &window);

	vk::raii::Context                raiiContext;      // was "context"
	vk::raii::Instance               instance       = nullptr;
	vk::raii::DebugUtilsMessengerEXT debugMessenger = nullptr;
	vk::raii::SurfaceKHR             surface        = nullptr;
	vk::raii::PhysicalDevice         physicalDevice = nullptr;
	vk::raii::Device                 device         = nullptr;
	uint32_t                         queueIndex     = ~0;
	vk::raii::Queue                  queue          = nullptr;
	vk::raii::CommandPool            commandPool    = nullptr;

	// helpers used by everything else
	uint32_t findMemoryType(uint32_t typeFilter, vk::MemoryPropertyFlags properties);
	std::pair<vk::raii::Buffer, vk::raii::DeviceMemory> createBuffer(vk::DeviceSize size, vk::BufferUsageFlags usage, vk::MemoryPropertyFlags properties);
	void copyBuffer(vk::raii::Buffer &srcBuffer, vk::raii::Buffer &dstBuffer, vk::DeviceSize size);
	std::pair<vk::raii::Image, vk::raii::DeviceMemory> createImage(uint32_t width, uint32_t height, vk::Format format, vk::ImageTiling tiling, vk::ImageUsageFlags usage, vk::MemoryPropertyFlags properties);
	vk::raii::ImageView     createImageView(vk::Image const &image, vk::Format format);
	vk::raii::CommandBuffer beginSingleTimeCommands();
	void                    endSingleTimeCommands(vk::raii::CommandBuffer &&commandBuffer);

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