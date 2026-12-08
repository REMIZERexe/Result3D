#pragma once
#include "Common.h"
#include "core/Window.h"

class VulkanContext;

class Swapchain
{
  public:
	Swapchain(VulkanContext &ctx, Window &win);
	void recreate();

	vk::raii::SwapchainKHR           handle = nullptr;   // was swapChain
	std::vector<vk::Image>           images;             // was swapChainImages
	vk::SurfaceFormatKHR             surfaceFormat;      // was swapChainSurfaceFormat
	vk::Extent2D                     extent;             // was swapChainExtent
	std::vector<vk::raii::ImageView> imageViews;         // was swapChainImageViews

	vk::Format 			   depthFormat 		= vk::Format::eUndefined;
	vk::raii::Image        depthImage       = nullptr;
	vk::raii::DeviceMemory depthImageMemory = nullptr;
	vk::raii::ImageView    depthImageView   = nullptr;

	vk::raii::Image        colorImage       = nullptr;
	vk::raii::DeviceMemory colorImageMemory = nullptr;
	vk::raii::ImageView    colorImageView   = nullptr;

  private:
	VulkanContext &context;
	Window        &window;

	void create();              // was createSwapChain
	void createImageViews();
	void cleanup();             // was cleanupSwapChain
	void createDepthResources();
	void createColorResources();

	static uint32_t                chooseSwapMinImageCount(vk::SurfaceCapabilitiesKHR const &);
	static vk::SurfaceFormatKHR    chooseSwapSurfaceFormat(const std::vector<vk::SurfaceFormatKHR> &);
	static vk::PresentModeKHR      chooseSwapPresentMode(std::vector<vk::PresentModeKHR> const &);
	vk::Extent2D                   chooseSwapExtent(vk::SurfaceCapabilitiesKHR const &);
};