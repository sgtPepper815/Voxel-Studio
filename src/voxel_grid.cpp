#include "voxel_grid.h"
#include "voxel_grid.h"
#include "voxel_grid.h"
#include "voxel_grid.h"
#include "voxel_grid.h"

#include <stdexcept>
#include <algorithm>
#include <cmath>

VoxelGrid::VoxelGrid(int width, int height, int depth)
	: m_width(width), m_height(height), m_depth(depth)
{
	if (width <= 0 || height <= 0 || depth <= 0)
	{
		throw std::invalid_argument("Dimensions must be positive!");
	}

	m_densities.resize(width * height * depth);
}

void VoxelGrid::setVoxel(int x, int y, int z, float density)
{
	if (density < 0.0f || density > 1.0f || !std::isfinite(density))
	{
		throw std::invalid_argument("Density must be between 0 and 1!");
	}

	m_densities[calculateIndex(x, y, z)] = density;
}

bool VoxelGrid::isSet(int x, int y, int z) const
{
	return getDensity(x,y,z) > 0;
}

float VoxelGrid::getDensity(int x, int y, int z) const
{
	return m_densities[calculateIndex(x,y,z)];
}

void VoxelGrid::clear()
{
	std::fill(m_densities.begin(), m_densities.end(), 0.0f);
}

std::size_t VoxelGrid::calculateIndex(int x, int y, int z) const
{
	if (x < 0 || x >= m_width || y < 0 || y >= m_height || z < 0 || z >= m_depth)
	{
		throw std::out_of_range("Coordinates outside of valid area!");
	}

	std::size_t index = z * m_width * m_height + y * m_width + x;

	return index;
}
