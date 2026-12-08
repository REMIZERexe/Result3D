#include "graphics/Swapchain.h"
#include "graphics/VulkanContext.h"

Swapchain::Swapchain(VulkanContext &ctx, Window &win) :
    context(ctx), window(win)
{
	create();
	createImageViews();
	createColorResources();
	createDepthResources();
}

void Swapchain::create()
{
	vk::SurfaceCapabilitiesKHR surfaceCapabilities = context.physicalDevice.getSurfaceCapabilitiesKHR(*context.surface);
	extent                                         = chooseSwapExtent(surfaceCapabilities);
	uint32_t minImageCount                         = chooseSwapMinImageCount(surfaceCapabilities);

	std::vector<vk::SurfaceFormatKHR> availableFormats = context.physicalDevice.getSurfaceFormatsKHR(*context.surface);
	surfaceFormat                                      = chooseSwapSurfaceFormat(availableFormats);

	std::vector<vk::PresentModeKHR> availablePresentModes = context.physicalDevice.getSurfacePresentModesKHR(*context.surface);
	vk::PresentModeKHR              presentMode           = chooseSwapPresentMode(availablePresentModes);

	vk::SwapchainCreateInfoKHR swapChainCreateInfo{.surface          = *context.surface,
	                                               .minImageCount    = minImageCount,
	                                               .imageFormat      = surfaceFormat.format,
	                                               .imageColorSpace  = surfaceFormat.colorSpace,
	                                               .imageExtent      = extent,
	                                               .imageArrayLayers = 1,
	                                               .imageUsage       = vk::ImageUsageFlagBits::eColorAttachment,
	                                               .imageSharingMode = vk::SharingMode::eExclusive,
	                                               .preTransform     = surfaceCapabilities.currentTransform,
	                                               .compositeAlpha   = vk::CompositeAlphaFlagBitsKHR::eOpaque,
	                                               .presentMode      = presentMode,
	                                               .clipped          = true};

	handle = vk::raii::SwapchainKHR(context.device, swapChainCreateInfo);
	images = handle.getImages();
}

void Swapchain::createImageViews()
{
	assert(imageViews.empty());

	imageViews.reserve(images.size());
	for (auto &image : images)
	{
		imageViews.emplace_back(context.createImageView(image, surfaceFormat.format, vk::ImageAspectFlagBits::eColor, 1));
	}
}

void Swapchain::cleanup()
{
	imageViews.clear();
	handle = nullptr;

	colorImageView   = nullptr;
	colorImage       = nullptr;
	colorImageMemory = nullptr;

	depthImageView   = nullptr;
	depthImage       = nullptr;
	depthImageMemory = nullptr;
}

void Swapchain::recreate()
{
	int width = 0, height = 0;
	window.getFramebufferSize(width, height);
	while ((width == 0 || height == 0) && !window.shouldClose())
	{
		window.getFramebufferSize(width, height);
		window.waitEvents();
	}
	if (window.shouldClose())
	{
		return;
	}

	context.device.waitIdle();

	cleanup();
	create();
	createImageViews();
	createColorResources();
	createDepthResources();
}

void Swapchain::createDepthResources()
{
	depthFormat = context.findSupportedFormat(
	    {vk::Format::eD32Sfloat, vk::Format::eD32SfloatS8Uint, vk::Format::eD24UnormS8Uint},
	    vk::ImageTiling::eOptimal,
	    vk::FormatFeatureFlagBits::eDepthStencilAttachment);

	std::tie(depthImage, depthImageMemory) = context.createImage(extent.width,
	                                                   extent.height,
													   1,
													   context.msaaSamples,
	                                                   depthFormat,
	                                                   vk::ImageTiling::eOptimal,
	                                                   vk::ImageUsageFlagBits::eDepthStencilAttachment,
	                                                   vk::MemoryPropertyFlagBits::eDeviceLocal);

	depthImageView = context.createImageView(*depthImage, depthFormat, vk::ImageAspectFlagBits::eDepth, 1);
}

void Swapchain::createColorResources()
{
	std::tie(colorImage, colorImageMemory) = context.createImage(
	    extent.width, extent.height, 1,
	    context.msaaSamples,
	    surfaceFormat.format,
	    vk::ImageTiling::eOptimal,
	    vk::ImageUsageFlagBits::eTransientAttachment | vk::ImageUsageFlagBits::eColorAttachment,
	    vk::MemoryPropertyFlagBits::eDeviceLocal);

	colorImageView = context.createImageView(*colorImage, surfaceFormat.format, vk::ImageAspectFlagBits::eColor, 1);
}

uint32_t Swapchain::chooseSwapMinImageCount(vk::SurfaceCapabilitiesKHR const &surfaceCapabilities)
{
	auto minImageCount = std::max(3u, surfaceCapabilities.minImageCount);
	if ((0 < surfaceCapabilities.maxImageCount) && (surfaceCapabilities.maxImageCount < minImageCount))
	{
		minImageCount = surfaceCapabilities.maxImageCount;
	}
	return minImageCount;
}

vk::SurfaceFormatKHR Swapchain::chooseSwapSurfaceFormat(const std::vector<vk::SurfaceFormatKHR> &availableFormats)
{
	assert(!availableFormats.empty());
	const auto formatIt = std::ranges::find_if(
	    availableFormats,
	    [](const auto &format) { return format.format == vk::Format::eB8G8R8A8Srgb && format.colorSpace == vk::ColorSpaceKHR::eSrgbNonlinear; });
	return formatIt != availableFormats.end() ? *formatIt : availableFormats[0];
}

vk::PresentModeKHR Swapchain::chooseSwapPresentMode(std::vector<vk::PresentModeKHR> const &availablePresentModes)
{
	assert(std::ranges::any_of(availablePresentModes, [](auto presentMode) { return presentMode == vk::PresentModeKHR::eFifo; }));
	return std::ranges::any_of(availablePresentModes,
	                           [](const vk::PresentModeKHR value) { return vk::PresentModeKHR::eMailbox == value; }) ?
	           vk::PresentModeKHR::eMailbox :
	           vk::PresentModeKHR::eFifo;
}

vk::Extent2D Swapchain::chooseSwapExtent(vk::SurfaceCapabilitiesKHR const &capabilities)
{
	if (capabilities.currentExtent.width != std::numeric_limits<uint32_t>::max())
	{
		return capabilities.currentExtent;
	}
	int width, height;
	window.getFramebufferSize(width, height);

	return {
	    std::clamp<uint32_t>(width, capabilities.minImageExtent.width, capabilities.maxImageExtent.width),
	    std::clamp<uint32_t>(height, capabilities.minImageExtent.height, capabilities.maxImageExtent.height)};
}