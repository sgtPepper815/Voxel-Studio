#include <gtest/gtest.h>
#include "../src/voxel_grid.h"

TEST(VoxelGridTest, InitiallyEmpty)
{
    // Arrange
    VoxelGrid grid(10, 10, 10);

    // Act & Assert
    for (int z = 0; z < 10; ++z)
    {
        for (int y = 0; y < 10; ++y)
        {
            for (int x = 0; x < 10; ++x)
            {
                EXPECT_FALSE(grid.isSet(x, y, z));
            }
        }
    }
}

TEST(VoxelGridTest, SetVoxel)
{
    // Arrange
    VoxelGrid grid(10, 10, 10);

    // Act
    grid.setVoxel(2, 3, 4, 0.5f);

    // Assert
    EXPECT_TRUE(grid.isSet(2,3,4));
    EXPECT_FALSE(grid.isSet(2, 3, 5));
    EXPECT_FLOAT_EQ(grid.getDensity(2,3,4), 0.5f);
}

TEST(VoxelGridTest, InvalidCoordinates)
{
    VoxelGrid grid(10, 10, 10);

    EXPECT_THROW(grid.setVoxel(-2, 3, 4, 0.5f), std::out_of_range);
    EXPECT_THROW(grid.setVoxel(2, 3, 4, 1.5f), std::invalid_argument);
    EXPECT_THROW(grid.isSet(-2, 3, 4), std::out_of_range);
    EXPECT_THROW(grid.getDensity(-2, 3, 4), std::out_of_range);
}