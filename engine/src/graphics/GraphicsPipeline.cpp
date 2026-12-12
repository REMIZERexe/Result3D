#include "graphics/GraphicsPipeline.h"

GraphicsPipeline::GraphicsPipeline(VulkanContext &ctx, vk::Format colorFormat, vk::Format depthFormat) :
    context(ctx)
{
	createDescriptorSetLayout();
	createGraphicsPipeline(colorFormat, depthFormat);
}

void GraphicsPipeline::createDescriptorSetLayout()
{
	// set 0: per-frame data
	vk::DescriptorSetLayoutBinding uboBinding{.binding = 0, .descriptorType = vk::DescriptorType::eUniformBuffer, .descriptorCount = 1, .stageFlags = vk::ShaderStageFlagBits::eVertex};
	vk::DescriptorSetLayoutCreateInfo frameInfo{.bindingCount = 1, .pBindings = &uboBinding};
	descriptorSetLayout = vk::raii::DescriptorSetLayout(context.device, frameInfo);

	// set 1: per-material data
	vk::DescriptorSetLayoutBinding matBinding{.binding = 0, .descriptorType = vk::DescriptorType::eCombinedImageSampler, .descriptorCount = 1, .stageFlags = vk::ShaderStageFlagBits::eFragment};
	vk::DescriptorSetLayoutCreateInfo matFrameInfo{.bindingCount = 1, .pBindings = &matBinding};
	materialSetLayout = vk::raii::DescriptorSetLayout(context.device, matFrameInfo);
}

void GraphicsPipeline::createGraphicsPipeline(vk::Format colorFormat, vk::Format depthFormat)
{
	vk::raii::ShaderModule shaderModule = createShaderModule(readFile("shaders/slang.spv"));

	vk::PipelineShaderStageCreateInfo vertShaderStageInfo{.stage = vk::ShaderStageFlagBits::eVertex, .module = shaderModule, .pName = "vertMain"};
	vk::PipelineShaderStageCreateInfo fragShaderStageInfo{.stage = vk::ShaderStageFlagBits::eFragment, .module = shaderModule, .pName = "fragMain"};
	vk::PipelineShaderStageCreateInfo shaderStages[] = {vertShaderStageInfo, fragShaderStageInfo};

	auto                                     bindingDescription    = Vertex::getBindingDescription();
	auto                                     attributeDescriptions = Vertex::getAttributeDescriptions();
	vk::PipelineVertexInputStateCreateInfo   vertexInputInfo{.vertexBindingDescriptionCount   = 1,
	                                                         .pVertexBindingDescriptions      = &bindingDescription,
	                                                         .vertexAttributeDescriptionCount = static_cast<uint32_t>(attributeDescriptions.size()),
	                                                         .pVertexAttributeDescriptions    = attributeDescriptions.data()};
	vk::PipelineInputAssemblyStateCreateInfo inputAssembly{.topology = vk::PrimitiveTopology::eTriangleList};
	vk::PipelineViewportStateCreateInfo      viewportState{.viewportCount = 1, .scissorCount = 1};

	vk::PipelineRasterizationStateCreateInfo rasterizer{.depthClampEnable        = vk::False,
	                                                    .rasterizerDiscardEnable = vk::False,
	                                                    .polygonMode             = vk::PolygonMode::eFill,
	                                                    .cullMode                = vk::CullModeFlagBits::eBack,
	                                                    .frontFace               = vk::FrontFace::eCounterClockwise,
	                                                    .depthBiasEnable         = vk::False,
	                                                    .lineWidth               = 1.0f};

	vk::PipelineMultisampleStateCreateInfo multisampling{.rasterizationSamples = context.msaaSamples, .sampleShadingEnable = vk::True, .minSampleShading = 0.2f};

	vk::PipelineColorBlendAttachmentState colorBlendAttachment{
	    .blendEnable    = vk::False,
	    .colorWriteMask = vk::ColorComponentFlagBits::eR | vk::ColorComponentFlagBits::eG | vk::ColorComponentFlagBits::eB | vk::ColorComponentFlagBits::eA};

	vk::PipelineColorBlendStateCreateInfo colorBlending{
	    .logicOpEnable = vk::False, .logicOp = vk::LogicOp::eCopy, .attachmentCount = 1, .pAttachments = &colorBlendAttachment};

	std::vector<vk::DynamicState>      dynamicStates = {vk::DynamicState::eViewport, vk::DynamicState::eScissor};
	vk::PipelineDynamicStateCreateInfo dynamicState{.dynamicStateCount = static_cast<uint32_t>(dynamicStates.size()), .pDynamicStates = dynamicStates.data()};

	vk::PushConstantRange        pushRange{.stageFlags = vk::ShaderStageFlagBits::eVertex, .offset = 0, .size = sizeof(glm::mat4)};
	std::array<vk::DescriptorSetLayout, 2> setLayouts{*descriptorSetLayout, *materialSetLayout};
	vk::PipelineLayoutCreateInfo pipelineLayoutInfo{.setLayoutCount = static_cast<uint32_t>(setLayouts.size()), .pSetLayouts = setLayouts.data(), .pushConstantRangeCount = 1, .pPushConstantRanges = &pushRange};
	layout = vk::raii::PipelineLayout(context.device, pipelineLayoutInfo);

	vk::PipelineDepthStencilStateCreateInfo depthStencil{
		.depthTestEnable       = vk::True,
		.depthWriteEnable      = vk::True,
		.depthCompareOp        = vk::CompareOp::eLess,
		.depthBoundsTestEnable = vk::False,
		.stencilTestEnable     = vk::False};

	vk::StructureChain<vk::GraphicsPipelineCreateInfo, vk::PipelineRenderingCreateInfo> pipelineCreateInfoChain = {
	    {.stageCount          = 2,
	     .pStages             = shaderStages,
	     .pVertexInputState   = &vertexInputInfo,
	     .pInputAssemblyState = &inputAssembly,
	     .pViewportState      = &viewportState,
	     .pRasterizationState = &rasterizer,
	     .pMultisampleState   = &multisampling,
		 .pDepthStencilState  = &depthStencil,
	     .pColorBlendState    = &colorBlending,
	     .pDynamicState       = &dynamicState,
	     .layout              = layout,
	     .renderPass          = nullptr},
	    {.colorAttachmentCount = 1, .pColorAttachmentFormats = &colorFormat, .depthAttachmentFormat = depthFormat}};

	handle = vk::raii::Pipeline(context.device, nullptr, pipelineCreateInfoChain.get<vk::GraphicsPipelineCreateInfo>());
}

vk::raii::ShaderModule GraphicsPipeline::createShaderModule(const std::vector<char> &code) const
{
	vk::ShaderModuleCreateInfo createInfo{.codeSize = code.size(), .pCode = reinterpret_cast<const uint32_t *>(code.data())};
	vk::raii::ShaderModule     shaderModule{context.device, createInfo};

	return shaderModule;
}

std::vector<char> GraphicsPipeline::readFile(const std::string &filename)
{
	std::ifstream file(filename, std::ios::ate | std::ios::binary);
	if (!file.is_open())
	{
		throw std::runtime_error("Result3D: Failed to open file: " + filename);
	}
	std::vector<char> buffer(file.tellg());
	file.seekg(0, std::ios::beg);
	file.read(buffer.data(), static_cast<std::streamsize>(buffer.size()));
	file.close();
	return buffer;
}