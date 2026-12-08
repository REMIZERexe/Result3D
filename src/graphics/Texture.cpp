#include "graphics/Texture.h"

// This must appear in exactly ONE .cpp file in the whole project.
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

Texture::Texture(VulkanContext &ctx, const std::string &path) :
    context(ctx)
{
	createTextureImage(path);
	createTextureImageView();
	createTextureSampler();
}

void Texture::createTextureImage(const std::string &path)
{
	int      texWidth, texHeight, texChannels;
	stbi_uc* pixels = stbi_load(TEXTURE_PATH.c_str(), &texWidth, &texHeight, &texChannels, STBI_rgb_alpha);
	mipLevels = static_cast<uint32_t>(std::floor(std::log2(std::max(texWidth, texHeight)))) + 1;

	if (!pixels)
	{
		throw std::runtime_error("failed to load texture image: " + path);
	}

	vk::DeviceSize imageSize = static_cast<vk::DeviceSize>(texWidth) * texHeight * 4;

	auto [stagingBuffer, stagingBufferMemory] =
	    context.createBuffer(imageSize, vk::BufferUsageFlagBits::eTransferSrc, vk::MemoryPropertyFlagBits::eHostVisible | vk::MemoryPropertyFlagBits::eHostCoherent);

	void *data = stagingBufferMemory.mapMemory(0, imageSize);
	memcpy(data, pixels, imageSize);
	stagingBufferMemory.unmapMemory();

	stbi_image_free(pixels);

	std::tie(image, imageMemory) = context.createImage(texWidth,
	                                                   texHeight,
													   mipLevels,
													   vk::SampleCountFlagBits::e1,
	                                                   vk::Format::eR8G8B8A8Srgb,
	                                                   vk::ImageTiling::eOptimal,
	                                                   vk::ImageUsageFlagBits::eTransferDst | vk::ImageUsageFlagBits::eTransferSrc | vk::ImageUsageFlagBits::eSampled,
	                                                   vk::MemoryPropertyFlagBits::eDeviceLocal);

	vk::raii::CommandBuffer commandBuffer = context.beginSingleTimeCommands();
	transitionImageLayout(commandBuffer, image, vk::ImageLayout::eUndefined, vk::ImageLayout::eTransferDstOptimal, mipLevels);
	copyBufferToImage(commandBuffer, stagingBuffer, image, static_cast<uint32_t>(texWidth), static_cast<uint32_t>(texHeight));
	generateMipmaps(commandBuffer, image, vk::Format::eR8G8B8A8Srgb, texWidth, texHeight, mipLevels);
	context.endSingleTimeCommands(std::move(commandBuffer));
}

void Texture::createTextureImageView()
{
	imageView = context.createImageView(*image, vk::Format::eR8G8B8A8Srgb, vk::ImageAspectFlagBits::eColor, mipLevels);
}

void Texture::createTextureSampler()
{
	vk::PhysicalDeviceProperties properties = context.physicalDevice.getProperties();
	vk::SamplerCreateInfo        samplerInfo{.magFilter        = vk::Filter::eLinear,
	                                         .minFilter        = vk::Filter::eLinear,
	                                         .mipmapMode       = vk::SamplerMipmapMode::eLinear,
	                                         .addressModeU     = vk::SamplerAddressMode::eRepeat,
	                                         .addressModeV     = vk::SamplerAddressMode::eRepeat,
	                                         .addressModeW     = vk::SamplerAddressMode::eRepeat,
	                                         .mipLodBias       = 0.0f,
	                                         .anisotropyEnable = vk::True,
	                                         .maxAnisotropy    = properties.limits.maxSamplerAnisotropy,
	                                         .compareEnable    = vk::False,
	                                         .compareOp        = vk::CompareOp::eAlways,
											 .minLod           = 0.0f,
											 .maxLod           = vk::LodClampNone};
	sampler = vk::raii::Sampler(context.device, samplerInfo);
}

void Texture::transitionImageLayout(vk::raii::CommandBuffer &commandBuffer, const vk::raii::Image &targetImage, vk::ImageLayout oldLayout, vk::ImageLayout newLayout, uint32_t mipLevels)
{
	vk::ImageMemoryBarrier barrier{.oldLayout           = oldLayout,
	                               .newLayout           = newLayout,
	                               .srcQueueFamilyIndex = vk::QueueFamilyIgnored,
	                               .dstQueueFamilyIndex = vk::QueueFamilyIgnored,
	                               .image               = targetImage,
	                               .subresourceRange    = {.aspectMask = vk::ImageAspectFlagBits::eColor, .levelCount = mipLevels, .layerCount = 1}};

	vk::PipelineStageFlags sourceStage;
	vk::PipelineStageFlags destinationStage;

	if (oldLayout == vk::ImageLayout::eUndefined && newLayout == vk::ImageLayout::eTransferDstOptimal)
	{
		barrier.srcAccessMask = {};
		barrier.dstAccessMask = vk::AccessFlagBits::eTransferWrite;

		sourceStage      = vk::PipelineStageFlagBits::eTopOfPipe;
		destinationStage = vk::PipelineStageFlagBits::eTransfer;
	}
	else if (oldLayout == vk::ImageLayout::eTransferDstOptimal && newLayout == vk::ImageLayout::eShaderReadOnlyOptimal)
	{
		barrier.srcAccessMask = vk::AccessFlagBits::eTransferWrite;
		barrier.dstAccessMask = vk::AccessFlagBits::eShaderRead;

		sourceStage      = vk::PipelineStageFlagBits::eTransfer;
		destinationStage = vk::PipelineStageFlagBits::eFragmentShader;
	}
	else
	{
		throw std::invalid_argument("unsupported layout transition!");
	}
	commandBuffer.pipelineBarrier(sourceStage, destinationStage, {}, {}, {}, barrier);
}

void Texture::copyBufferToImage(vk::raii::CommandBuffer &commandBuffer, const vk::raii::Buffer &buffer, vk::raii::Image &targetImage, uint32_t width, uint32_t height)
{
	vk::BufferImageCopy region{.bufferOffset      = 0,
	                           .bufferRowLength   = 0,
	                           .bufferImageHeight = 0,
	                           .imageSubresource  = {.aspectMask = vk::ImageAspectFlagBits::eColor, .mipLevel = 0, .baseArrayLayer = 0, .layerCount = 1},
	                           .imageOffset       = {0, 0, 0},
	                           .imageExtent       = {width, height, 1}};
	commandBuffer.copyBufferToImage(buffer, targetImage, vk::ImageLayout::eTransferDstOptimal, region);
}

void Texture::generateMipmaps(vk::raii::CommandBuffer &commandBuffer, vk::raii::Image &image, vk::Format imageFormat, int32_t texWidth, int32_t texHeight, uint32_t mipLevels)
{
	vk::FormatProperties formatProperties = context.physicalDevice.getFormatProperties(imageFormat);
	if (!(formatProperties.optimalTilingFeatures & vk::FormatFeatureFlagBits::eSampledImageFilterLinear))
	{
		throw std::runtime_error("texture image format does not support linear blitting!");
	}

	vk::ImageMemoryBarrier barrier = {.srcAccessMask       = vk::AccessFlagBits::eTransferWrite,
	                                  .dstAccessMask       = vk::AccessFlagBits::eTransferRead,
	                                  .oldLayout           = vk::ImageLayout::eTransferDstOptimal,
	                                  .newLayout           = vk::ImageLayout::eTransferSrcOptimal,
	                                  .srcQueueFamilyIndex = vk::QueueFamilyIgnored,
	                                  .dstQueueFamilyIndex = vk::QueueFamilyIgnored,
	                                  .image               = image,
									  .subresourceRange    = {.aspectMask = vk::ImageAspectFlagBits::eColor, .levelCount = 1, .layerCount = 1}};
	
	int32_t mipWidth  = texWidth;
	int32_t mipHeight = texHeight;

	for (uint32_t i = 1; i < mipLevels; i++)
	{
		barrier.subresourceRange.baseMipLevel = i - 1;
		barrier.oldLayout                     = vk::ImageLayout::eTransferDstOptimal;
		barrier.newLayout                     = vk::ImageLayout::eTransferSrcOptimal;
		barrier.srcAccessMask                 = vk::AccessFlagBits::eTransferWrite;
		barrier.dstAccessMask                 = vk::AccessFlagBits::eTransferRead;

		commandBuffer.pipelineBarrier(vk::PipelineStageFlagBits::eTransfer, vk::PipelineStageFlagBits::eTransfer, {}, {}, {}, barrier);

		vk::ImageBlit blit = {.srcSubresource = {.aspectMask = vk::ImageAspectFlagBits::eColor, .mipLevel = i - 1, .layerCount = 1},
							  .srcOffsets     = std::array<vk::Offset3D, 2>({{}, {mipWidth, mipHeight, 1}}),
							  .dstSubresource = {.aspectMask = vk::ImageAspectFlagBits::eColor, .mipLevel = i, .layerCount = 1},
							  .dstOffsets     = std::array<vk::Offset3D, 2>({{}, {1 < mipWidth ? mipWidth / 2 : 1, 1 < mipHeight ? mipHeight / 2 : 1, 1}})};

		commandBuffer.blitImage(image, vk::ImageLayout::eTransferSrcOptimal, image, vk::ImageLayout::eTransferDstOptimal, blit, vk::Filter::eLinear);

		barrier.oldLayout     = vk::ImageLayout::eTransferSrcOptimal;
		barrier.newLayout     = vk::ImageLayout::eShaderReadOnlyOptimal;
		barrier.srcAccessMask = vk::AccessFlagBits::eTransferRead;
		barrier.dstAccessMask = vk::AccessFlagBits::eShaderRead;

		commandBuffer.pipelineBarrier(vk::PipelineStageFlagBits::eTransfer, vk::PipelineStageFlagBits::eFragmentShader, {}, {}, {}, barrier);

		if (1 < mipWidth)
		{
			mipWidth /= 2;
		}
		if (1 < mipHeight)
		{
			mipHeight /= 2;
		}
	}

	barrier.subresourceRange.baseMipLevel = mipLevels - 1;
	barrier.oldLayout                     = vk::ImageLayout::eTransferDstOptimal;
	barrier.newLayout                     = vk::ImageLayout::eShaderReadOnlyOptimal;
	barrier.srcAccessMask                 = vk::AccessFlagBits::eTransferWrite;
	barrier.dstAccessMask                 = vk::AccessFlagBits::eShaderRead;

	commandBuffer.pipelineBarrier(vk::PipelineStageFlagBits::eTransfer, vk::PipelineStageFlagBits::eFragmentShader, {}, {}, {}, barrier);
}