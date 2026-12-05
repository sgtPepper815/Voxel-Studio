#include "scene.h"
#include "voxel_generator.h"

#include <stdexcept>

void Scene::createVoxelGrid(int width, int height, int depth)
{
	m_voxelGrid = std::make_unique<VoxelGrid>(width, height, depth);
}

void Scene::createVoxelSphere(const glm::vec3& center, float radius)
{
	if (!m_voxelGrid)
	{
		throw std::runtime_error("No voxel grid available!");
	}

	VoxelGenerator::generateSphere(*m_voxelGrid, center, radius);
}
