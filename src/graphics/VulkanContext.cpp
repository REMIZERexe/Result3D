#include "graphics/VulkanContext.h"
#include "graphics/Swapchain.h"

static const std::vector<char const *> validationLayers = {
    "VK_LAYER_KHRONOS_validation"};

#ifdef NDEBUG
constexpr bool enableValidationLayers = false;
#else
constexpr bool enableValidationLayers = true;
#endif

static VKAPI_ATTR vk::Bool32 VKAPI_CALL debugCallback(vk::DebugUtilsMessageSeverityFlagBitsEXT severity, vk::DebugUtilsMessageTypeFlagsEXT type, const vk::DebugUtilsMessengerCallbackDataEXT *pCallbackData, void *)
{
	if (severity == vk::DebugUtilsMessageSeverityFlagBitsEXT::eError || severity == vk::DebugUtilsMessageSeverityFlagBitsEXT::eWarning)
	{
		std::cerr << "validation layer: type " << to_string(type) << " msg: " << pCallbackData->pMessage << std::endl;
	}

	return vk::False;
}

static std::vector<const char *> getRequiredInstanceExtensions()
{
	uint32_t glfwExtensionCount = 0;
	auto     glfwExtensions     = glfwGetRequiredInstanceExtensions(&glfwExtensionCount);

	std::vector extensions(glfwExtensions, glfwExtensions + glfwExtensionCount);
	if (enableValidationLayers)
	{
		extensions.push_back(vk::EXTDebugUtilsExtensionName);
	}

	return extensions;
}

VulkanContext::VulkanContext(Window &window) : swapchain(*this, window)
{
	createInstance();
	setupDebugMessenger();
	createSurface(window);
	pickPhysicalDevice();
	createLogicalDevice();
	createCommandPool();
	createColorResources();
}

void VulkanContext::createInstance()
{
	constexpr vk::ApplicationInfo appInfo{.pApplicationName   = "Result3D",
	                                      .applicationVersion = VK_MAKE_VERSION(1, 0, 0),
	                                      .pEngineName        = "Result",
	                                      .engineVersion      = VK_MAKE_VERSION(1, 0, 0),
	                                      .apiVersion         = vk::ApiVersion14};

	// Get the required layers
	std::vector<char const *> requiredLayers;
	if (enableValidationLayers)
	{
		requiredLayers.assign(validationLayers.begin(), validationLayers.end());
	}

	// Check if the required layers are supported by the Vulkan implementation.
	auto layerProperties    = raiiContext.enumerateInstanceLayerProperties();
	auto unsupportedLayerIt = std::ranges::find_if(requiredLayers,
	                                               [&layerProperties](auto const &requiredLayer) {
		                                               return std::ranges::none_of(layerProperties,
		                                                                           [requiredLayer](auto const &layerProperty) { return strcmp(layerProperty.layerName, requiredLayer) == 0; });
	                                               });
	if (unsupportedLayerIt != requiredLayers.end())
	{
		throw std::runtime_error("Required layer not supported: " + std::string(*unsupportedLayerIt));
	}

	// Get the required extensions.
	auto requiredExtensions = getRequiredInstanceExtensions();

	// Check if the required extensions are supported by the Vulkan implementation.
	auto extensionProperties = raiiContext.enumerateInstanceExtensionProperties();
	auto unsupportedPropertyIt =
	    std::ranges::find_if(requiredExtensions,
	                         [&extensionProperties](auto const &requiredExtension) {
		                         return std::ranges::none_of(extensionProperties,
		                                                     [requiredExtension](auto const &extensionProperty) { return strcmp(extensionProperty.extensionName, requiredExtension) == 0; });
	                         });
	if (unsupportedPropertyIt != requiredExtensions.end())
	{
		throw std::runtime_error("Required extension not supported: " + std::string(*unsupportedPropertyIt));
	}

	vk::InstanceCreateInfo createInfo{.pApplicationInfo        = &appInfo,
	                                  .enabledLayerCount       = static_cast<uint32_t>(requiredLayers.size()),
	                                  .ppEnabledLayerNames     = requiredLayers.data(),
	                                  .enabledExtensionCount   = static_cast<uint32_t>(requiredExtensions.size()),
	                                  .ppEnabledExtensionNames = requiredExtensions.data()};
	instance = vk::raii::Instance(raiiContext, createInfo);
}

void VulkanContext::setupDebugMessenger()
{
	if (!enableValidationLayers)
		return;

	vk::DebugUtilsMessageSeverityFlagsEXT severityFlags(vk::DebugUtilsMessageSeverityFlagBitsEXT::eWarning |
	                                                    vk::DebugUtilsMessageSeverityFlagBitsEXT::eError);
	vk::DebugUtilsMessageTypeFlagsEXT     messageTypeFlags(
        vk::DebugUtilsMessageTypeFlagBitsEXT::eGeneral | vk::DebugUtilsMessageTypeFlagBitsEXT::ePerformance | vk::DebugUtilsMessageTypeFlagBitsEXT::eValidation);
	vk::DebugUtilsMessengerCreateInfoEXT debugUtilsMessengerCreateInfoEXT{.messageSeverity = severityFlags,
	                                                                      .messageType     = messageTypeFlags,
	                                                                      .pfnUserCallback = &debugCallback};
	debugMessenger = instance.createDebugUtilsMessengerEXT(debugUtilsMessengerCreateInfoEXT);
}

void VulkanContext::createSurface(Window &window)
{
	VkSurfaceKHR _surface;
	if (glfwCreateWindowSurface(*instance, window.handle(), nullptr, &_surface) != 0)
	{
		throw std::runtime_error("failed to create window surface!");
	}
	surface = vk::raii::SurfaceKHR(instance, _surface);
}

bool VulkanContext::isDeviceSuitable(vk::raii::PhysicalDevice const &physicalDevice)
{
	// Check if the physicalDevice supports the Vulkan 1.3 API version
	bool supportsVulkan1_3 = physicalDevice.getProperties().apiVersion >= VK_API_VERSION_1_3;

	// Check if any of the queue families support both graphics and presentation to our surface
	auto     queueFamilies = physicalDevice.getQueueFamilyProperties();
	uint32_t qfpIndex      = 0;
	bool     supportsGraphicsAndPresent =
	    std::ranges::any_of(queueFamilies,
	                        [&physicalDevice, &surface = this->surface, &qfpIndex](auto const &qfp) {
		                        bool const suitable = (qfp.queueFlags & vk::QueueFlagBits::eGraphics) && physicalDevice.getSurfaceSupportKHR(qfpIndex, *surface);
		                        qfpIndex++;
		                        return suitable;
	                        });

	// Check if all required physicalDevice extensions are available
	auto availableDeviceExtensions = physicalDevice.enumerateDeviceExtensionProperties();
	bool supportsAllRequiredExtensions =
	    std::ranges::all_of(requiredDeviceExtension,
	                        [&availableDeviceExtensions](auto const &requiredDeviceExtension) {
		                        return std::ranges::any_of(availableDeviceExtensions,
		                                                   [requiredDeviceExtension](auto const &availableDeviceExtension) { return strcmp(availableDeviceExtension.extensionName, requiredDeviceExtension) == 0; });
	                        });

	// Check if the physicalDevice supports the required features
	auto features                 = physicalDevice.template getFeatures2<vk::PhysicalDeviceFeatures2,
	                                                                     vk::PhysicalDeviceVulkan13Features,
	                                                                     vk::PhysicalDeviceExtendedDynamicStateFeaturesEXT>();
	bool supportsRequiredFeatures = features.template get<vk::PhysicalDeviceFeatures2>().features.samplerAnisotropy &&
	                                features.template get<vk::PhysicalDeviceVulkan13Features>().dynamicRendering &&
	                                features.template get<vk::PhysicalDeviceExtendedDynamicStateFeaturesEXT>().extendedDynamicState;

	// Return true if the physicalDevice meets all the criteria
	return supportsVulkan1_3 && supportsGraphicsAndPresent && supportsAllRequiredExtensions && supportsRequiredFeatures;
}

void VulkanContext::pickPhysicalDevice()
{
	std::vector<vk::raii::PhysicalDevice> physicalDevices = instance.enumeratePhysicalDevices();
	auto const                            devIter         = std::ranges::find_if(physicalDevices, [&](auto const &physicalDevice) { return isDeviceSuitable(physicalDevice); });
	if (devIter == physicalDevices.end())
	{
		throw std::runtime_error("failed to find a suitable GPU!");
	}
	physicalDevice = *devIter;
	msaaSamples    = getMaxUsableSampleCount();
}

void VulkanContext::createLogicalDevice()
{
	std::vector<vk::QueueFamilyProperties> queueFamilyProperties = physicalDevice.getQueueFamilyProperties();

	// get the first index into queueFamilyProperties which supports both graphics and present
	for (uint32_t qfpIndex = 0; qfpIndex < queueFamilyProperties.size(); qfpIndex++)
	{
		if ((queueFamilyProperties[qfpIndex].queueFlags & vk::QueueFlagBits::eGraphics) &&
		    physicalDevice.getSurfaceSupportKHR(qfpIndex, *surface))
		{
			// found a queue family that supports both graphics and present
			queueIndex = qfpIndex;
			break;
		}
	}
	if (queueIndex == ~0)
	{
		throw std::runtime_error("Could not find a queue for graphics and present -> terminating");
	}

	// query for Vulkan 1.3 features
	vk::StructureChain<vk::PhysicalDeviceFeatures2, vk::PhysicalDeviceVulkan13Features, vk::PhysicalDeviceExtendedDynamicStateFeaturesEXT> featureChain = {
	    {.features = {.samplerAnisotropy = true}},                   // vk::PhysicalDeviceFeatures2
	    {.synchronization2 = true, .dynamicRendering = true},        // vk::PhysicalDeviceVulkan13Features
	    {.extendedDynamicState = true}                               // vk::PhysicalDeviceExtendedDynamicStateFeaturesEXT
	};

	// create a Device
	float                     queuePriority = 0.5f;
	vk::DeviceQueueCreateInfo deviceQueueCreateInfo{.queueFamilyIndex = queueIndex, .queueCount = 1, .pQueuePriorities = &queuePriority};
	vk::DeviceCreateInfo      deviceCreateInfo{.pNext                   = &featureChain.get<vk::PhysicalDeviceFeatures2>(),
	                                           .queueCreateInfoCount    = 1,
	                                           .pQueueCreateInfos       = &deviceQueueCreateInfo,
	                                           .enabledExtensionCount   = static_cast<uint32_t>(requiredDeviceExtension.size()),
	                                           .ppEnabledExtensionNames = requiredDeviceExtension.data()};

	device = vk::raii::Device(physicalDevice, deviceCreateInfo);
	queue  = vk::raii::Queue(device, queueIndex, 0);
}

void VulkanContext::createCommandPool()
{
	vk::CommandPoolCreateInfo poolInfo{.flags            = vk::CommandPoolCreateFlagBits::eResetCommandBuffer,
	                                   .queueFamilyIndex = queueIndex};
	commandPool = vk::raii::CommandPool(device, poolInfo);
}

uint32_t VulkanContext::findMemoryType(uint32_t typeFilter, vk::MemoryPropertyFlags properties)
{
	vk::PhysicalDeviceMemoryProperties memProperties = physicalDevice.getMemoryProperties();

	for (uint32_t i = 0; i < memProperties.memoryTypeCount; i++)
	{
		if ((typeFilter & (1 << i)) && (memProperties.memoryTypes[i].propertyFlags & properties) == properties)
		{
			return i;
		}
	}

	throw std::runtime_error("failed to find suitable memory type!");
}

vk::SampleCountFlagBits VulkanContext::getMaxUsableSampleCount()
{
  	vk::PhysicalDeviceProperties physicalDeviceProperties = physicalDevice.getProperties();

  	vk::SampleCountFlags counts = physicalDeviceProperties.limits.framebufferColorSampleCounts & physicalDeviceProperties.limits.framebufferDepthSampleCounts;
  	if (counts & vk::SampleCountFlagBits::e64) { return vk::SampleCountFlagBits::e64; }
  	if (counts & vk::SampleCountFlagBits::e32) { return vk::SampleCountFlagBits::e32; }
  	if (counts & vk::SampleCountFlagBits::e16) { return vk::SampleCountFlagBits::e16; }
  	if (counts & vk::SampleCountFlagBits::e8) { return vk::SampleCountFlagBits::e8; }
  	if (counts & vk::SampleCountFlagBits::e4) { return vk::SampleCountFlagBits::e4; }
  	if (counts & vk::SampleCountFlagBits::e2) { return vk::SampleCountFlagBits::e2; }

  	return vk::SampleCountFlagBits::e1;
}

std::pair<vk::raii::Buffer, vk::raii::DeviceMemory> VulkanContext::createBuffer(vk::DeviceSize size, vk::BufferUsageFlags usage, vk::MemoryPropertyFlags properties)
{
	vk::BufferCreateInfo   bufferInfo{.size = size, .usage = usage, .sharingMode = vk::SharingMode::eExclusive};
	vk::raii::Buffer       buffer          = vk::raii::Buffer(device, bufferInfo);
	vk::MemoryRequirements memRequirements = buffer.getMemoryRequirements();
	vk::MemoryAllocateInfo allocInfo{.allocationSize = memRequirements.size, .memoryTypeIndex = findMemoryType(memRequirements.memoryTypeBits, properties)};
	vk::raii::DeviceMemory bufferMemory = vk::raii::DeviceMemory(device, allocInfo);
	buffer.bindMemory(*bufferMemory, 0);
	return {std::move(buffer), std::move(bufferMemory)};
}

void VulkanContext::copyBuffer(vk::raii::Buffer &srcBuffer, vk::raii::Buffer &dstBuffer, vk::DeviceSize size)
{
	vk::raii::CommandBuffer commandCopyBuffer = beginSingleTimeCommands();
	commandCopyBuffer.copyBuffer(*srcBuffer, *dstBuffer, vk::BufferCopy{.size = size});
	endSingleTimeCommands(std::move(commandCopyBuffer));
}

void VulkanContext::createColorResources()
{
  vk::Format colorFormat = swapchain.surfaceFormat.format;

  std::tie(colorImage, colorImageMemory) = createImage(swapchain.extent.width,
                                                       swapchain.extent.height,
                                                       1,
                                                       msaaSamples,
                                                       colorFormat,
                                                       vk::ImageTiling::eOptimal,
                                                       vk::ImageUsageFlagBits::eTransientAttachment | vk::ImageUsageFlagBits::eColorAttachment,
                                                       vk::MemoryPropertyFlagBits::eDeviceLocal);
  colorImageView                         = createImageView(colorImage, colorFormat, vk::ImageAspectFlagBits::eColor, 1);
}

std::pair<vk::raii::Image, vk::raii::DeviceMemory> VulkanContext::createImage(uint32_t width, uint32_t height, uint32_t mipLevels, vk::SampleCountFlagBits numSamples, vk::Format format, vk::ImageTiling tiling, vk::ImageUsageFlags usage, vk::MemoryPropertyFlags properties)
{
	vk::ImageCreateInfo imageInfo{.imageType   = vk::ImageType::e2D,
	                              .format      = format,
	                              .extent      = {width, height, 1},
	                              .mipLevels   = mipLevels,
	                              .arrayLayers = 1,
	                              .samples     = numSamples,
	                              .tiling      = tiling,
	                              .usage       = usage,
	                              .sharingMode = vk::SharingMode::eExclusive};

	vk::raii::Image image = vk::raii::Image(device, imageInfo);

	vk::MemoryRequirements memRequirements = image.getMemoryRequirements();
	vk::MemoryAllocateInfo allocInfo{.allocationSize  = memRequirements.size,
	                                 .memoryTypeIndex = findMemoryType(memRequirements.memoryTypeBits, properties)};
	vk::raii::DeviceMemory imageMemory = vk::raii::DeviceMemory(device, allocInfo);
	image.bindMemory(imageMemory, 0);

	return {std::move(image), std::move(imageMemory)};
}

vk::raii::ImageView VulkanContext::createImageView(vk::Image const &image, vk::Format format, vk::ImageAspectFlags aspectFlags, uint32_t mipLevels)
{
	vk::ImageViewCreateInfo viewInfo{
	    .image            = image,
	    .viewType         = vk::ImageViewType::e2D,
	    .format           = format,
	    .subresourceRange = {.aspectMask = aspectFlags, .baseMipLevel = 0, .levelCount = mipLevels, .baseArrayLayer = 0, .layerCount = 1}};
	return vk::raii::ImageView(device, viewInfo);
}

vk::raii::CommandBuffer VulkanContext::beginSingleTimeCommands()
{
	vk::CommandBufferAllocateInfo allocInfo{.commandPool = commandPool, .level = vk::CommandBufferLevel::ePrimary, .commandBufferCount = 1};
	vk::raii::CommandBuffer       commandBuffer = std::move(vk::raii::CommandBuffers(device, allocInfo).front());

	vk::CommandBufferBeginInfo beginInfo{.flags = vk::CommandBufferUsageFlagBits::eOneTimeSubmit};
	commandBuffer.begin(beginInfo);

	return std::move(commandBuffer);
}

void VulkanContext::endSingleTimeCommands(vk::raii::CommandBuffer &&commandBuffer)
{
	commandBuffer.end();

	vk::SubmitInfo submitInfo{.commandBufferCount = 1, .pCommandBuffers = &*commandBuffer};
	queue.submit(submitInfo, nullptr);
	queue.waitIdle();
}

vk::Format VulkanContext::findSupportedFormat(const std::vector<vk::Format> &candidates, vk::ImageTiling tiling, vk::FormatFeatureFlags features)
{
	for (vk::Format format : candidates)
	{
		vk::FormatProperties props = physicalDevice.getFormatProperties(format);
		if (tiling == vk::ImageTiling::eLinear && (props.linearTilingFeatures & features) == features)
			return format;
		if (tiling == vk::ImageTiling::eOptimal && (props.optimalTilingFeatures & features) == features)
			return format;
	}
	throw std::runtime_error("failed to find supported format!");
}