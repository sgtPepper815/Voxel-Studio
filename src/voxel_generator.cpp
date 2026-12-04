#include "voxel_generator.h"

void VoxelGenerator::generateSphere(VoxelGrid& grid, const glm::vec3& center, float radius)
{
	grid.clear();

	for (int z = 0; z < grid.getDepth(); z++)
	{
		for (int y = 0; y < grid.getHeight(); y++)
		{
			for (int x = 0; x < grid.getWidth(); x++)
			{
				if ((x-center.x)*(x-center.x)+(y-center.y)*(y-center.y)+(z-center.z)*(z-center.z) < radius * radius)
				{
					grid.setVoxel(x, y, z, 1.0f);
				}
			}
		}
	}
}
