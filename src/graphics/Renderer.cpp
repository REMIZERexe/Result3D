#include "graphics/Renderer.h"
#include "scene/Transform.h"
#include "scene/MeshRenderer.h"

constexpr uint32_t MAX_MATERIALS = 16;

Renderer::Renderer(VulkanContext &ctx, Window &win) :
    context(ctx),
    window(win),
    swapchain(ctx, win),
    graphicsPipeline(ctx, swapchain.surfaceFormat.format, swapchain.depthFormat)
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
	                                                {.type = vk::DescriptorType::eCombinedImageSampler, .descriptorCount = MAX_MATERIALS}}};
	vk::DescriptorPoolCreateInfo          poolInfo{.flags         = vk::DescriptorPoolCreateFlagBits::eFreeDescriptorSet,
	                                               .maxSets       = MAX_FRAMES_IN_FLIGHT + MAX_MATERIALS,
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
		vk::WriteDescriptorSet   write{.dstSet          = descriptorSets[i],
									.dstBinding      = 0,
									.dstArrayElement = 0,
									.descriptorCount = 1,
									.descriptorType  = vk::DescriptorType::eUniformBuffer,
									.pBufferInfo     = &bufferInfo};
		context.device.updateDescriptorSets(write, {});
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
	UniformBufferObject ubo{};
	ubo.view  = glm::lookAt(glm::vec3(2.0f, 2.0f, 2.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 1.0f));
	ubo.proj =
	    glm::perspective(glm::radians(45.0f), static_cast<float>(swapchain.extent.width) / static_cast<float>(swapchain.extent.height), 0.1f, 10.0f);

	memcpy(uniformBuffersMapped[currentImage], &ubo, sizeof(ubo));
}

void Renderer::recordCommandBuffer(uint32_t imageIndex, const Scene &scene)
{
	auto &commandBuffer = commandBuffers[frameIndex];
	commandBuffer.begin({});

	transition_image_layout(
	    swapchain.images[imageIndex],
	    vk::ImageLayout::eUndefined,
	    vk::ImageLayout::eColorAttachmentOptimal,

	    {},
	    vk::AccessFlagBits2::eColorAttachmentWrite,
	    vk::PipelineStageFlagBits2::eColorAttachmentOutput,
	    vk::PipelineStageFlagBits2::eColorAttachmentOutput,
		vk::ImageAspectFlagBits::eColor
	);

	transition_image_layout(
		*swapchain.colorImage,
		vk::ImageLayout::eUndefined,
		vk::ImageLayout::eColorAttachmentOptimal,
		{},
		vk::AccessFlagBits2::eColorAttachmentWrite,
		vk::PipelineStageFlagBits2::eColorAttachmentOutput,
		vk::PipelineStageFlagBits2::eColorAttachmentOutput,
		vk::ImageAspectFlagBits::eColor
	);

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
		.imageView          = *swapchain.colorImageView,
		.imageLayout        = vk::ImageLayout::eColorAttachmentOptimal,
		.resolveMode        = vk::ResolveModeFlagBits::eAverage,
		.resolveImageView   = *swapchain.imageViews[imageIndex],
		.resolveImageLayout = vk::ImageLayout::eColorAttachmentOptimal,
		.loadOp             = vk::AttachmentLoadOp::eClear,
		.storeOp            = vk::AttachmentStoreOp::eDontCare,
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
	commandBuffer.setViewport(0, vk::Viewport(0.0f, static_cast<float>(swapchain.extent.height), static_cast<float>(swapchain.extent.width), -static_cast<float>(swapchain.extent.height), 0.0f, 1.0f));
	commandBuffer.setScissor(0, vk::Rect2D(vk::Offset2D(0, 0), swapchain.extent));
	commandBuffer.bindDescriptorSets(vk::PipelineBindPoint::eGraphics, graphicsPipeline.layout, 0, *descriptorSets[frameIndex], nullptr);
	for (const auto &entity : scene.entities)
	{
		Transform    *transform    = entity->getComponent<Transform>();
		MeshRenderer *meshRenderer = entity->getComponent<MeshRenderer>();
		Material 	 *material 	   = entity->getComponent<Material>();
		if (transform && meshRenderer && material)
		{
			glm::mat4 model = transform->matrix();
			commandBuffer.pushConstants<glm::mat4>(*graphicsPipeline.layout, vk::ShaderStageFlagBits::eVertex, 0, model);
			commandBuffer.bindDescriptorSets(vk::PipelineBindPoint::eGraphics, graphicsPipeline.layout, 1, material->descriptorSet, nullptr);
			meshRenderer->mesh->draw(commandBuffer);
		}
	}

	commandBuffer.endRendering();

	transition_image_layout(
	    swapchain.images[imageIndex],
	    vk::ImageLayout::eColorAttachmentOptimal,
	    vk::ImageLayout::ePresentSrcKHR,
	    vk::AccessFlagBits2::eColorAttachmentWrite,
	    {},
	    vk::PipelineStageFlagBits2::eColorAttachmentOutput,
	    vk::PipelineStageFlagBits2::eBottomOfPipe,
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

void Renderer::drawFrame(const Scene &scene)
{
	auto fenceResult = context.device.waitForFences(*inFlightFences[frameIndex], vk::True, UINT64_MAX);
	if (fenceResult != vk::Result::eSuccess)
	{
		throw std::runtime_error("Result3D Renderer: Failed to wait for fence!");
	}

	auto [result, imageIndex] = swapchain.handle.acquireNextImage(UINT64_MAX, *presentCompleteSemaphores[frameIndex], nullptr);

	if (result == vk::Result::eErrorOutOfDateKHR)
	{
		swapchain.recreate();
		return;
	}

	if (result != vk::Result::eSuccess && result != vk::Result::eSuboptimalKHR)
	{
		assert(result == vk::Result::eTimeout || result == vk::Result::eNotReady);
		throw std::runtime_error("Result3D Renderer: Failed to acquire swap chain image!");
	}
	updateUniformBuffer(frameIndex);

	context.device.resetFences(*inFlightFences[frameIndex]);

	commandBuffers[frameIndex].reset();
	recordCommandBuffer(imageIndex, scene);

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

	if ((result == vk::Result::eSuboptimalKHR) || (result == vk::Result::eErrorOutOfDateKHR) || window.framebufferResized)
	{
		window.framebufferResized = false;
		swapchain.recreate();
	}
	else
	{
		assert(result == vk::Result::eSuccess);
	}
	frameIndex = (frameIndex + 1) % MAX_FRAMES_IN_FLIGHT;
}

void Renderer::registerMaterial(Material &material)
{
	vk::DescriptorSetAllocateInfo allocInfo{.descriptorPool = descriptorPool, .descriptorSetCount = 1, .pSetLayouts = &*graphicsPipeline.materialSetLayout};
	materialSets.emplace_back(std::move(context.device.allocateDescriptorSets(allocInfo).front()));
	material.descriptorSet = *materialSets.back();

	// YOUR TURN: write the texture into this set.
	// It's the imageInfo + WriteDescriptorSet you just removed from
	// createDescriptorSets, adapted: the image view and sampler come from
	// *material.texture, and dstSet is material.descriptorSet.

	vk::DescriptorImageInfo  imageInfo{.sampler = material.texture->sampler, .imageView = material.texture->imageView, .imageLayout = vk::ImageLayout::eShaderReadOnlyOptimal};

	std::array<vk::WriteDescriptorSet, 1> descriptorWrites{{{.dstSet          = material.descriptorSet,
	                                                         .dstBinding      = 0,
	                                                         .dstArrayElement = 0,
	                                                         .descriptorCount = 1,
	                                                         .descriptorType  = vk::DescriptorType::eCombinedImageSampler,
	                                                         .pImageInfo      = &imageInfo}}};
	context.device.updateDescriptorSets(descriptorWrites, {});
}