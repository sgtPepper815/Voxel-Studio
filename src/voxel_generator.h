#pragma once
#include <glm//glm.hpp>

#include "voxel_grid.h"

class VoxelGenerator
{
public:
	static void generateSphere(VoxelGrid& grid, const glm::vec3& center, float radius);
private:

};