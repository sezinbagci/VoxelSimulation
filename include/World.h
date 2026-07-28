#pragma once

#include "Block.h"

#include <cstddef>
#include <vector>

class World
{
public:
    World(
        int width,
        int depth
    );

    void Generate();
    void Draw() const;

    Block* GetBlockAt(
        int x,
        int y,
        int z
    );

    const Block* GetBlockAt(
        int x,
        int y,
        int z
    ) const;

    bool AddBlock(
        int x,
        int y,
        int z,
        BlockType type
    );

    bool RemoveBlock(
        int x,
        int y,
        int z
    );

    std::size_t GetBlockCount() const;

    int GetWidth() const;
    int GetDepth() const;

private:
    void GenerateTerrain();
    void GenerateTrees();

    void AddTree(
        int x,
        int groundY,
        int z
    );

    bool IsInsideWorld(
        int x,
        int z
    ) const;

    int GetTerrainHeight(
        int x,
        int z
    ) const;

    int width;
    int depth;

    std::vector<Block> blocks;
};