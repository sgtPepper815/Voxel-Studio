#pragma once
#include <memory>
#include <glm/glm.hpp>

#include "voxel_grid.h"

class Scene
{
public:
	Scene() = default;
	Scene(Scene&) = delete;
	Scene& operator=(Scene&) = delete;
	~Scene() = default;

	const VoxelGrid* getVoxelGrid() const { return m_voxelGrid.get(); }
	void createVoxelGrid(int width, int height, int depth);
	void createVoxelSphere(const glm::vec3& center, float radius);
private:
	std::unique_ptr<VoxelGrid> m_voxelGrid;
};