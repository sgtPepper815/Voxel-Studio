#pragma once
#include <vector>

class VoxelGrid
{
public:
	VoxelGrid(int width, int height, int depth);


	void setVoxel(int x, int y, int z, float density);
	bool isSet(int x, int y, int  z) const;
	float getDensity(int x, int y, int z) const;
	void clear();

	int getWidth() const { return m_width; }
	int getHeight() const { return m_height; }
	int getDepth() const { return m_depth; }

private:

	size_t m_width = 0, m_height = 0, m_depth = 0;
	std::vector<float> m_densities;

	std::size_t calculateIndex(int x, int y, int z) const;

};