#pragma once
#include "Common.h"
#include "core/Window.h"
#include "graphics/VulkanContext.h"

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

  private:
	VulkanContext &context;
	Window        &window;

	void create();              // was createSwapChain
	void createImageViews();
	void cleanup();             // was cleanupSwapChain

	static uint32_t                chooseSwapMinImageCount(vk::SurfaceCapabilitiesKHR const &);
	static vk::SurfaceFormatKHR    chooseSwapSurfaceFormat(const std::vector<vk::SurfaceFormatKHR> &);
	static vk::PresentModeKHR      chooseSwapPresentMode(std::vector<vk::PresentModeKHR> const &);
	vk::Extent2D                   chooseSwapExtent(vk::SurfaceCapabilitiesKHR const &);
};