#pragma once

#include "BlockType.h"
#include "raylib.h"

class Block
{
public:
    Block(
        Vector3 position,
        BlockType type
    );

    void Draw() const;

    Vector3 GetPosition() const;
    BoundingBox GetBoundingBox() const;

    BlockType GetType() const;
    void SetType(BlockType newType);

    bool IsAir() const;
    bool IsSolid() const;
    bool IsTransparent() const;

private:
    Color GetColor() const;

    Vector3 position;
    BlockType type;
};