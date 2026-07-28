#include "World.h"

#include <cmath>

World::World(
    int width,
    int depth
)
    : width(width),
      depth(depth)
{
    Generate();
}

void World::Generate()
{
    blocks.clear();

    GenerateTerrain();
    GenerateTrees();
}

void World::Draw() const
{
    /*
     * Önce opak blokları çiziyoruz.
     */
    for (const Block& block : blocks)
    {
        if (
            !block.IsTransparent() &&
            !block.IsAir()
        )
        {
            block.Draw();
        }
    }

    /*
     * Yaprak ve su gibi şeffaf blokları
     * daha sonra çiziyoruz.
     */
    for (const Block& block : blocks)
    {
        if (
            block.IsTransparent() &&
            !block.IsAir()
        )
        {
            block.Draw();
        }
    }
}

Block* World::GetBlockAt(
    int x,
    int y,
    int z
)
{
    for (Block& block : blocks)
    {
        const Vector3 position =
            block.GetPosition();

        if (
            static_cast<int>(position.x) == x &&
            static_cast<int>(position.y) == y &&
            static_cast<int>(position.z) == z
        )
        {
            return &block;
        }
    }

    return nullptr;
}

const Block* World::GetBlockAt(
    int x,
    int y,
    int z
) const
{
    for (const Block& block : blocks)
    {
        const Vector3 position =
            block.GetPosition();

        if (
            static_cast<int>(position.x) == x &&
            static_cast<int>(position.y) == y &&
            static_cast<int>(position.z) == z
        )
        {
            return &block;
        }
    }

    return nullptr;
}

bool World::AddBlock(
    int x,
    int y,
    int z,
    BlockType type
)
{
    if (
        type == BlockType::Air ||
        GetBlockAt(x, y, z) != nullptr
    )
    {
        return false;
    }

    blocks.emplace_back(
        Vector3{
            static_cast<float>(x),
            static_cast<float>(y),
            static_cast<float>(z)
        },
        type
    );

    return true;
}

bool World::RemoveBlock(
    int x,
    int y,
    int z
)
{
    for (
        auto iterator = blocks.begin();
        iterator != blocks.end();
        iterator++
    )
    {
        const Vector3 position =
            iterator->GetPosition();

        if (
            static_cast<int>(position.x) == x &&
            static_cast<int>(position.y) == y &&
            static_cast<int>(position.z) == z
        )
        {
            blocks.erase(iterator);
            return true;
        }
    }

    return false;
}

std::size_t World::GetBlockCount() const
{
    return blocks.size();
}

int World::GetWidth() const
{
    return width;
}

int World::GetDepth() const
{
    return depth;
}

void World::GenerateTerrain()
{
    const int minimumX =
        -(width / 2);

    const int minimumZ =
        -(depth / 2);

    const int maximumX =
        minimumX + width;

    const int maximumZ =
        minimumZ + depth;

    for (
        int x = minimumX;
        x < maximumX;
        x++
    )
    {
        for (
            int z = minimumZ;
            z < maximumZ;
            z++
        )
        {
            const int terrainHeight =
                GetTerrainHeight(x, z);

            for (
                int y = 0;
                y <= terrainHeight;
                y++
            )
            {
                BlockType blockType;

                if (y == terrainHeight)
                {
                    blockType =
                        BlockType::Grass;
                }
                else if (
                    y >= terrainHeight - 2
                )
                {
                    blockType =
                        BlockType::Dirt;
                }
                else
                {
                    blockType =
                        BlockType::Stone;
                }

                AddBlock(
                    x,
                    y,
                    z,
                    blockType
                );
            }
        }
    }
}

void World::GenerateTrees()
{
    const int treePositions[][2] = {
        {-7, -6},
        {6, -5},
        {-5, 5},
        {7, 6},
        {0, -7}
    };

    const int treeCount =
        static_cast<int>(
            sizeof(treePositions) /
            sizeof(treePositions[0])
        );

    for (
        int index = 0;
        index < treeCount;
        index++
    )
    {
        const int x =
            treePositions[index][0];

        const int z =
            treePositions[index][1];

        if (!IsInsideWorld(x, z))
        {
            continue;
        }

        const int groundY =
            GetTerrainHeight(x, z);

        AddTree(
            x,
            groundY,
            z
        );
    }
}

void World::AddTree(
    int x,
    int groundY,
    int z
)
{
    const int trunkHeight = 4;

    /*
     * Ağaç gövdesi
     */
    for (
        int height = 1;
        height <= trunkHeight;
        height++
    )
    {
        AddBlock(
            x,
            groundY + height,
            z,
            BlockType::Wood
        );
    }

    /*
     * Alt yaprak katmanı
     */
    const int lowerLeafY =
        groundY + trunkHeight;

    for (int offsetX = -2; offsetX <= 2; offsetX++)
    {
        for (int offsetZ = -2; offsetZ <= 2; offsetZ++)
        {
            if (
                std::abs(offsetX) +
                std::abs(offsetZ) >
                3
            )
            {
                continue;
            }

            AddBlock(
                x + offsetX,
                lowerLeafY,
                z + offsetZ,
                BlockType::Leaves
            );
        }
    }

    /*
     * Üst yaprak katmanı
     */
    const int upperLeafY =
        lowerLeafY + 1;

    for (int offsetX = -1; offsetX <= 1; offsetX++)
    {
        for (int offsetZ = -1; offsetZ <= 1; offsetZ++)
        {
            AddBlock(
                x + offsetX,
                upperLeafY,
                z + offsetZ,
                BlockType::Leaves
            );
        }
    }

    AddBlock(
        x,
        upperLeafY + 1,
        z,
        BlockType::Leaves
    );
}

bool World::IsInsideWorld(
    int x,
    int z
) const
{
    const int minimumX =
        -(width / 2);

    const int minimumZ =
        -(depth / 2);

    const int maximumX =
        minimumX + width;

    const int maximumZ =
        minimumZ + depth;

    return
        x >= minimumX &&
        x < maximumX &&
        z >= minimumZ &&
        z < maximumZ;
}

int World::GetTerrainHeight(
    int x,
    int z
) const
{
    const float heightValue =
        std::sin(
            static_cast<float>(x) *
            0.30f
        ) +
        std::cos(
            static_cast<float>(z) *
            0.28f
        );

    const int terrainHeight =
        2 +
        static_cast<int>(
            std::round(heightValue)
        );

    return
        terrainHeight < 1
            ? 1
            : terrainHeight;
}