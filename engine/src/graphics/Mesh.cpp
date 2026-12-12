#include "graphics/Mesh.h"

#define TINYOBJLOADER_IMPLEMENTATION
#include <tiny_obj_loader.h>

#include <unordered_map>

Mesh::Mesh(VulkanContext &context, const std::vector<Vertex> &vertices, const std::vector<uint32_t> &indices)
{
	indexCount = static_cast<uint32_t>(indices.size());

	{
		vk::DeviceSize bufferSize = sizeof(vertices[0]) * vertices.size();

		auto [stagingBuffer, stagingBufferMemory] =
		    context.createBuffer(bufferSize, vk::BufferUsageFlagBits::eTransferSrc, vk::MemoryPropertyFlagBits::eHostVisible | vk::MemoryPropertyFlagBits::eHostCoherent);

		void *dataStaging = stagingBufferMemory.mapMemory(0, bufferSize);
		memcpy(dataStaging, vertices.data(), bufferSize);
		stagingBufferMemory.unmapMemory();

		std::tie(vertexBuffer, vertexBufferMemory) =
		    context.createBuffer(bufferSize, vk::BufferUsageFlagBits::eVertexBuffer | vk::BufferUsageFlagBits::eTransferDst, vk::MemoryPropertyFlagBits::eDeviceLocal);

		context.copyBuffer(stagingBuffer, vertexBuffer, bufferSize);
	}

	{
		vk::DeviceSize bufferSize = sizeof(indices[0]) * indices.size();

		auto [stagingBuffer, stagingBufferMemory] =
		    context.createBuffer(bufferSize, vk::BufferUsageFlagBits::eTransferSrc, vk::MemoryPropertyFlagBits::eHostVisible | vk::MemoryPropertyFlagBits::eHostCoherent);

		void *data = stagingBufferMemory.mapMemory(0, bufferSize);
		memcpy(data, indices.data(), (size_t) bufferSize);
		stagingBufferMemory.unmapMemory();

		std::tie(indexBuffer, indexBufferMemory) =
		    context.createBuffer(bufferSize, vk::BufferUsageFlagBits::eIndexBuffer | vk::BufferUsageFlagBits::eTransferDst, vk::MemoryPropertyFlagBits::eDeviceLocal);

		context.copyBuffer(stagingBuffer, indexBuffer, bufferSize);
	}
}

Mesh Mesh::createTriangle(VulkanContext &context)
{
	const std::vector<Vertex> vertices = {
	    {{-0.5f, -0.5f, 0.0f}, {1.0f, 0.0f, 0.0f}, {1.0f, 0.0f}},
	    {{0.5f, -0.5f, 0.0f}, {0.0f, 1.0f, 0.0f}, {0.0f, 0.0f}},
	    {{0.5f, 0.5f, 0.0f}, {0.0f, 0.0f, 1.0f}, {0.0f, 1.0f}},
	};

	const std::vector<uint32_t> indices = {0, 1, 2};

	return Mesh(context, vertices, indices);
}

Mesh Mesh::createQuad(VulkanContext &context)
{
	const std::vector<Vertex> vertices = {
	    {{-0.5f, -0.5f, 0.0f}, {1.0f, 0.0f, 0.0f}, {1.0f, 0.0f}},
	    {{0.5f, -0.5f, 0.0f}, {0.0f, 1.0f, 0.0f}, {0.0f, 0.0f}},
	    {{0.5f, 0.5f, 0.0f}, {0.0f, 0.0f, 1.0f}, {0.0f, 1.0f}},
	    {{-0.5f, 0.5f, 0.0f}, {1.0f, 1.0f, 1.0f}, {1.0f, 1.0f}},
	};

	const std::vector<uint32_t> indices = {0, 1, 2, 2, 3, 0};

	return Mesh(context, vertices, indices);
}

Mesh Mesh::createCube(VulkanContext &context)
{
    const std::vector<Vertex> vertices = {
        // Front (-Y)
        {{-0.5f, -0.5f, -0.5f}, {1, 1, 1}, {0, 1}},
        {{ 0.5f, -0.5f, -0.5f}, {1, 1, 1}, {1, 1}},
        {{ 0.5f, -0.5f,  0.5f}, {1, 1, 1}, {1, 0}},
        {{-0.5f, -0.5f,  0.5f}, {1, 1, 1}, {0, 0}},

        // Back (+Y)
        {{ 0.5f,  0.5f, -0.5f}, {1, 1, 1}, {0, 1}},
        {{-0.5f,  0.5f, -0.5f}, {1, 1, 1}, {1, 1}},
        {{-0.5f,  0.5f,  0.5f}, {1, 1, 1}, {1, 0}},
        {{ 0.5f,  0.5f,  0.5f}, {1, 1, 1}, {0, 0}},

        // Left (-X)
        {{-0.5f,  0.5f, -0.5f}, {1, 1, 1}, {0, 1}},
        {{-0.5f, -0.5f, -0.5f}, {1, 1, 1}, {1, 1}},
        {{-0.5f, -0.5f,  0.5f}, {1, 1, 1}, {1, 0}},
        {{-0.5f,  0.5f,  0.5f}, {1, 1, 1}, {0, 0}},

        // Right (+X)
        {{ 0.5f, -0.5f, -0.5f}, {1, 1, 1}, {0, 1}},
        {{ 0.5f,  0.5f, -0.5f}, {1, 1, 1}, {1, 1}},
        {{ 0.5f,  0.5f,  0.5f}, {1, 1, 1}, {1, 0}},
        {{ 0.5f, -0.5f,  0.5f}, {1, 1, 1}, {0, 0}},

        // Top (+Z)
        {{-0.5f, -0.5f,  0.5f}, {1, 1, 1}, {0, 1}},
        {{ 0.5f, -0.5f,  0.5f}, {1, 1, 1}, {1, 1}},
        {{ 0.5f,  0.5f,  0.5f}, {1, 1, 1}, {1, 0}},
        {{-0.5f,  0.5f,  0.5f}, {1, 1, 1}, {0, 0}},

        // Bottom (-Z)
        {{ 0.5f, -0.5f, -0.5f}, {1, 1, 1}, {0, 1}},
        {{-0.5f, -0.5f, -0.5f}, {1, 1, 1}, {1, 1}},
        {{-0.5f,  0.5f, -0.5f}, {1, 1, 1}, {1, 0}},
        {{ 0.5f,  0.5f, -0.5f}, {1, 1, 1}, {0, 0}}
    };

    const std::vector<uint32_t> indices = {
        0, 1, 2, // Front
        2, 3, 0,
        4, 5, 6, // Back
        6, 7, 4,
        8, 9, 10, // Left
        10, 11, 8,
        12, 13, 14, // Right
        14, 15, 12,
        16, 17, 18, // Top
        18, 19, 16,
        20, 21, 22, // Bottom
        22, 23, 20
    };

    return Mesh(context, vertices, indices);
}

Mesh Mesh::loadModel(VulkanContext &context, const std::string &path)
{
	tinyobj::attrib_t                attrib;
	std::vector<tinyobj::shape_t>    shapes;
	std::vector<tinyobj::material_t> materials;
	std::string                      warn, err;

	if (!tinyobj::LoadObj(&attrib, &shapes, &materials, &warn, &err, path.c_str()))
	{
		throw std::runtime_error(warn + err);
	}

	std::vector<Vertex>   vertices;
	std::vector<uint32_t> indices;

	std::unordered_map<Vertex, uint32_t> uniqueVertices;

	for (const auto &shape : shapes)
	{
		for (const auto &index : shape.mesh.indices)
		{
			Vertex vertex{};
			vertex.pos = {
			    attrib.vertices[3 * index.vertex_index + 0],
			    attrib.vertices[3 * index.vertex_index + 1],
			    attrib.vertices[3 * index.vertex_index + 2]};
			vertex.texCoord = {
			    attrib.texcoords[2 * index.texcoord_index + 0],
			    1.0f - attrib.texcoords[2 * index.texcoord_index + 1]};
			vertex.color = {1.0f, 1.0f, 1.0f};

			auto [it, inserted] = uniqueVertices.insert({vertex, static_cast<uint32_t>(vertices.size())});
			if (inserted)
			{
				vertices.push_back(vertex);
			}
			indices.push_back(it->second);
		}
	}

	return Mesh(context, vertices, indices);
}

void Mesh::draw(vk::raii::CommandBuffer &commandBuffer) const
{
	commandBuffer.bindVertexBuffers(0, *vertexBuffer, {0});
	commandBuffer.bindIndexBuffer(*indexBuffer, 0, vk::IndexTypeValue<decltype(indices)::value_type>::value);
	commandBuffer.drawIndexed(indexCount, 1, 0, 0, 0);
}