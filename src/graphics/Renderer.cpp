#include "graphics/Renderer.h"

Renderer::Renderer(VulkanContext &ctx, Window &win) :
    context(ctx),
    window(win),
    swapchain(ctx, win),
    graphicsPipeline(ctx, swapchain.surfaceFormat.format, swapchain.depthFormat),
    texture(ctx, "textures/cat.jpg"),
    mesh(Mesh::loadModel(ctx))
{
	createUniformBuffers();
	createDescriptorPool();
	createDescriptorSets();
	createCommandBuffers();
	createSyncObjects();
}

void Renderer::createUniformBuffers()
{
	for (size_t i = 0; i < MAX_FRAMES_IN_FLIGHT; i++)
	{
		vk::DeviceSize bufferSize = sizeof(UniformBufferObject);
		auto [buffer, bufferMem]  = context.createBuffer(
            bufferSize, vk::BufferUsageFlagBits::eUniformBuffer, vk::MemoryPropertyFlagBits::eHostVisible | vk::MemoryPropertyFlagBits::eHostCoherent);
		uniformBuffers.emplace_back(std::move(buffer));
		uniformBuffersMemory.emplace_back(std::move(bufferMem));
		uniformBuffersMapped.emplace_back(uniformBuffersMemory.back().mapMemory(0, bufferSize));
	}
}

void Renderer::createDescriptorPool()
{
	std::array<vk::DescriptorPoolSize, 2> poolSize{{{.type = vk::DescriptorType::eUniformBuffer, .descriptorCount = MAX_FRAMES_IN_FLIGHT},
	                                                {.type = vk::DescriptorType::eCombinedImageSampler, .descriptorCount = MAX_FRAMES_IN_FLIGHT}}};
	vk::DescriptorPoolCreateInfo          poolInfo{.flags         = vk::DescriptorPoolCreateFlagBits::eFreeDescriptorSet,
	                                               .maxSets       = MAX_FRAMES_IN_FLIGHT,
	                                               .poolSizeCount = static_cast<uint32_t>(poolSize.size()),
	                                               .pPoolSizes    = poolSize.data()};
	descriptorPool = vk::raii::DescriptorPool(context.device, poolInfo);
}

void Renderer::createDescriptorSets()
{
	std::vector<vk::DescriptorSetLayout> layouts(MAX_FRAMES_IN_FLIGHT, graphicsPipeline.descriptorSetLayout);
	vk::DescriptorSetAllocateInfo        allocInfo{
	           .descriptorPool     = descriptorPool,
	           .descriptorSetCount = static_cast<uint32_t>(layouts.size()),
	           .pSetLayouts        = layouts.data()};

	descriptorSets.clear();
	descriptorSets = context.device.allocateDescriptorSets(allocInfo);

	for (size_t i = 0; i < MAX_FRAMES_IN_FLIGHT; i++)
	{
		vk::DescriptorBufferInfo bufferInfo{.buffer = uniformBuffers[i], .offset = 0, .range = sizeof(UniformBufferObject)};
		vk::DescriptorImageInfo  imageInfo{.sampler = texture.sampler, .imageView = texture.imageView, .imageLayout = vk::ImageLayout::eShaderReadOnlyOptimal};

		std::array<vk::WriteDescriptorSet, 2> descriptorWrites{{{.dstSet          = descriptorSets[i],
		                                                         .dstBinding      = 0,
		                                                         .dstArrayElement = 0,
		                                                         .descriptorCount = 1,
		                                                         .descriptorType  = vk::DescriptorType::eUniformBuffer,
		                                                         .pBufferInfo     = &bufferInfo},
		                                                        {.dstSet          = descriptorSets[i],
		                                                         .dstBinding      = 1,
		                                                         .dstArrayElement = 0,
		                                                         .descriptorCount = 1,
		                                                         .descriptorType  = vk::DescriptorType::eCombinedImageSampler,
		                                                         .pImageInfo      = &imageInfo}}};
		context.device.updateDescriptorSets(descriptorWrites, {});
	}
}

void Renderer::createCommandBuffers()
{
	commandBuffers.clear();
	vk::CommandBufferAllocateInfo allocInfo{.commandPool = context.commandPool, .level = vk::CommandBufferLevel::ePrimary, .commandBufferCount = MAX_FRAMES_IN_FLIGHT};
	commandBuffers = vk::raii::CommandBuffers(context.device, allocInfo);
}

void Renderer::createSyncObjects()
{
	assert(presentCompleteSemaphores.empty() && renderFinishedSemaphores.empty() && inFlightFences.empty());

	for (size_t i = 0; i < swapchain.images.size(); i++)
	{
		renderFinishedSemaphores.emplace_back(context.device, vk::SemaphoreCreateInfo());
	}

	for (size_t i = 0; i < MAX_FRAMES_IN_FLIGHT; i++)
	{
		presentCompleteSemaphores.emplace_back(context.device, vk::SemaphoreCreateInfo());
		inFlightFences.emplace_back(context.device, vk::FenceCreateInfo{.flags = vk::FenceCreateFlagBits::eSignaled});
	}
}

void Renderer::updateUniformBuffer(uint32_t currentImage)
{
	static auto startTime = std::chrono::high_resolution_clock::now();

	auto  currentTime = std::chrono::high_resolution_clock::now();
	float time        = std::chrono::duration<float>(currentTime - startTime).count();

	UniformBufferObject ubo{};
	ubo.model = glm::rotate(glm::mat4(1.0f), time * glm::radians(90.0f), glm::vec3(0.0f, 0.0f, 1.0f));
	ubo.view  = glm::lookAt(glm::vec3(2.0f, 2.0f, 2.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 1.0f));
	ubo.proj =
	    glm::perspective(glm::radians(45.0f), static_cast<float>(swapchain.extent.width) / static_cast<float>(swapchain.extent.height), 0.1f, 10.0f);

	memcpy(uniformBuffersMapped[currentImage], &ubo, sizeof(ubo));
}

void Renderer::recordCommandBuffer(uint32_t imageIndex)
{
	auto &commandBuffer = commandBuffers[frameIndex];
	commandBuffer.begin({});

	// Before starting rendering, transition the swapchain image to vk::ImageLayout::eColorAttachmentOptimal
	transition_image_layout(
	    swapchain.images[imageIndex],
	    vk::ImageLayout::eUndefined,
	    vk::ImageLayout::eColorAttachmentOptimal,

	    {},                                                        // srcAccessMask (no need to wait for previous operations)
	    vk::AccessFlagBits2::eColorAttachmentWrite,                // dstAccessMask
	    vk::PipelineStageFlagBits2::eColorAttachmentOutput,        // srcStage
	    vk::PipelineStageFlagBits2::eColorAttachmentOutput,        // dstStage
		vk::ImageAspectFlagBits::eColor
	);

	transition_image_layout(
		*context.colorImage,
		vk::ImageLayout::eUndefined,
		vk::ImageLayout::eColorAttachmentOptimal,
		vk::AccessFlagBits2::eColorAttachmentWrite,
		vk::AccessFlagBits2::eColorAttachmentWrite,
		vk::PipelineStageFlagBits2::eColorAttachmentOutput,
		vk::PipelineStageFlagBits2::eColorAttachmentOutput,
		vk::ImageAspectFlagBits::eColor);

	transition_image_layout(
		*swapchain.depthImage,
		vk::ImageLayout::eUndefined,
		vk::ImageLayout::eDepthAttachmentOptimal,

		vk::AccessFlagBits2::eDepthStencilAttachmentWrite,
		vk::AccessFlagBits2::eDepthStencilAttachmentRead | vk::AccessFlagBits2::eDepthStencilAttachmentWrite,
		vk::PipelineStageFlagBits2::eEarlyFragmentTests | vk::PipelineStageFlagBits2::eLateFragmentTests,
		vk::PipelineStageFlagBits2::eEarlyFragmentTests | vk::PipelineStageFlagBits2::eLateFragmentTests,
		vk::ImageAspectFlagBits::eDepth
	);

	vk::ClearValue              clearColor     = vk::ClearColorValue(0.0f, 0.0f, 0.0f, 1.0f);
	vk::RenderingAttachmentInfo attachmentInfo = {
	    .imageView          = context.colorImageView,
		.imageLayout        = vk::ImageLayout::eColorAttachmentOptimal,
		.resolveMode        = vk::ResolveModeFlagBits::eAverage,
		.resolveImageView   = swapchain.imageViews[imageIndex],
		.resolveImageLayout = vk::ImageLayout::eColorAttachmentOptimal,
		.loadOp             = vk::AttachmentLoadOp::eClear,
		.storeOp            = vk::AttachmentStoreOp::eStore,
		.clearValue         = clearColor};
	
	vk::ClearValue depthClear = vk::ClearDepthStencilValue{.depth = 1.0f, .stencil = 0};
	vk::RenderingAttachmentInfo depthAttachmentInfo = {
		.imageView   = swapchain.depthImageView,
		.imageLayout = vk::ImageLayout::eDepthAttachmentOptimal,
		.loadOp      = vk::AttachmentLoadOp::eClear,
		.storeOp     = vk::AttachmentStoreOp::eDontCare,
		.clearValue  = depthClear};

	vk::RenderingInfo renderingInfo = {
	    .renderArea           = {.offset = {0, 0}, .extent = swapchain.extent},
	    .layerCount           = 1,
	    .colorAttachmentCount = 1,
	    .pColorAttachments    = &attachmentInfo,
		.pDepthAttachment     = &depthAttachmentInfo};
	commandBuffer.beginRendering(renderingInfo);
	commandBuffer.bindPipeline(vk::PipelineBindPoint::eGraphics, *graphicsPipeline.handle);
	// Negative height flips Y for Vulkan; see Uniform buffers.
	commandBuffer.setViewport(0, vk::Viewport(0.0f, static_cast<float>(swapchain.extent.height), static_cast<float>(swapchain.extent.width), -static_cast<float>(swapchain.extent.height), 0.0f, 1.0f));
	commandBuffer.setScissor(0, vk::Rect2D(vk::Offset2D(0, 0), swapchain.extent));
	commandBuffer.bindDescriptorSets(vk::PipelineBindPoint::eGraphics, graphicsPipeline.layout, 0, *descriptorSets[frameIndex], nullptr);
	mesh.draw(commandBuffer);
	commandBuffer.endRendering();

	// After rendering, transition the swapchain image to vk::ImageLayout::ePresentSrcKHR
	transition_image_layout(
	    swapchain.images[imageIndex],
	    vk::ImageLayout::eColorAttachmentOptimal,
	    vk::ImageLayout::ePresentSrcKHR,
	    vk::AccessFlagBits2::eColorAttachmentWrite,                // srcAccessMask
	    {},                                                        // dstAccessMask
	    vk::PipelineStageFlagBits2::eColorAttachmentOutput,        // srcStage
	    vk::PipelineStageFlagBits2::eBottomOfPipe,                 // dstStage
		vk::ImageAspectFlagBits::eColor
	);
	commandBuffer.end();
}

void Renderer::transition_image_layout(
    vk::Image 				image,
    vk::ImageLayout         old_layout,
    vk::ImageLayout         new_layout,
    vk::AccessFlags2        src_access_mask,
    vk::AccessFlags2        dst_access_mask,
    vk::PipelineStageFlags2 src_stage_mask,
    vk::PipelineStageFlags2 dst_stage_mask,
	vk::ImageAspectFlags    aspectMask)
{
	vk::ImageMemoryBarrier2 barrier = {
	    .srcStageMask        = src_stage_mask,
	    .srcAccessMask       = src_access_mask,
	    .dstStageMask        = dst_stage_mask,
	    .dstAccessMask       = dst_access_mask,
	    .oldLayout           = old_layout,
	    .newLayout           = new_layout,
	    .srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
	    .dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
	    .image 				 = image,
	    .subresourceRange    = {
	        .aspectMask 	= aspectMask,
	        .baseMipLevel   = 0,
	        .levelCount     = 1,
	        .baseArrayLayer = 0,
	        .layerCount     = 1}};
	vk::DependencyInfo dependency_info = {
	    .dependencyFlags         = {},
	    .imageMemoryBarrierCount = 1,
	    .pImageMemoryBarriers    = &barrier};
	commandBuffers[frameIndex].pipelineBarrier2(dependency_info);
}

void Renderer::drawFrame()
{
	// Note: inFlightFences, presentCompleteSemaphores, and commandBuffers are indexed by frameIndex,
	//       while renderFinishedSemaphores is indexed by imageIndex
	auto fenceResult = context.device.waitForFences(*inFlightFences[frameIndex], vk::True, UINT64_MAX);
	if (fenceResult != vk::Result::eSuccess)
	{
		throw std::runtime_error("failed to wait for fence!");
	}

	auto [result, imageIndex] = swapchain.handle.acquireNextImage(UINT64_MAX, *presentCompleteSemaphores[frameIndex], nullptr);

	// Due to VULKAN_HPP_HANDLE_ERROR_OUT_OF_DATE_AS_SUCCESS being defined, eErrorOutOfDateKHR can be checked as a result
	// here and does not need to be caught by an exception.
	if (result == vk::Result::eErrorOutOfDateKHR)
	{
		swapchain.recreate();
		return;
	}
	// On other success codes than eSuccess and eSuboptimalKHR we just throw an exception.
	// On any error code, aquireNextImage already threw an exception.
	if (result != vk::Result::eSuccess && result != vk::Result::eSuboptimalKHR)
	{
		assert(result == vk::Result::eTimeout || result == vk::Result::eNotReady);
		throw std::runtime_error("failed to acquire swap chain image!");
	}
	updateUniformBuffer(frameIndex);

	// Only reset the fence if we are submitting work
	context.device.resetFences(*inFlightFences[frameIndex]);

	commandBuffers[frameIndex].reset();
	recordCommandBuffer(imageIndex);

	vk::PipelineStageFlags waitDestinationStageMask(vk::PipelineStageFlagBits::eColorAttachmentOutput);
	const vk::SubmitInfo   submitInfo{.waitSemaphoreCount   = 1,
	                                  .pWaitSemaphores      = &*presentCompleteSemaphores[frameIndex],
	                                  .pWaitDstStageMask    = &waitDestinationStageMask,
	                                  .commandBufferCount   = 1,
	                                  .pCommandBuffers      = &*commandBuffers[frameIndex],
	                                  .signalSemaphoreCount = 1,
	                                  .pSignalSemaphores    = &*renderFinishedSemaphores[imageIndex]};
	context.queue.submit(submitInfo, *inFlightFences[frameIndex]);

	const vk::PresentInfoKHR presentInfoKHR{.waitSemaphoreCount = 1,
	                                        .pWaitSemaphores    = &*renderFinishedSemaphores[imageIndex],
	                                        .swapchainCount     = 1,
	                                        .pSwapchains        = &*swapchain.handle,
	                                        .pImageIndices      = &imageIndex};
	result = context.queue.presentKHR(presentInfoKHR);
	// Due to VULKAN_HPP_HANDLE_ERROR_OUT_OF_DATE_AS_SUCCESS being defined, eErrorOutOfDateKHR can be checked as a result
	// here and does not need to be caught by an exception.
	if ((result == vk::Result::eSuboptimalKHR) || (result == vk::Result::eErrorOutOfDateKHR) || window.framebufferResized)
	{
		window.framebufferResized = false;
		swapchain.recreate();
	}
	else
	{
		// There are no other success codes than eSuccess; on any error code, presentKHR already threw an exception.
		assert(result == vk::Result::eSuccess);
	}
	frameIndex = (frameIndex + 1) % MAX_FRAMES_IN_FLIGHT;
}