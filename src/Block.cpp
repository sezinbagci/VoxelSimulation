#include "Block.h"

Block::Block(
    Vector3 position,
    BlockType type
)
    : position(position),
      type(type)
{
}

void Block::Draw() const
{
    if (IsAir())
    {
        return;
    }

    const Color blockColor =
        GetColor();

    DrawCube(
        position,
        1.0f,
        1.0f,
        1.0f,
        blockColor
    );

    /*
     * Su dışındaki blokların kenarlarını
     * daha belirgin gösteriyoruz.
     */
    if (type != BlockType::Water)
    {
        DrawCubeWires(
            position,
            1.0f,
            1.0f,
            1.0f,
            Fade(BLACK, 0.18f)
        );
    }
}

Vector3 Block::GetPosition() const
{
    return position;
}

BoundingBox Block::GetBoundingBox() const
{
    return BoundingBox{
        Vector3{
            position.x - 0.5f,
            position.y - 0.5f,
            position.z - 0.5f
        },
        Vector3{
            position.x + 0.5f,
            position.y + 0.5f,
            position.z + 0.5f
        }
    };
}

BlockType Block::GetType() const
{
    return type;
}

void Block::SetType(BlockType newType)
{
    type = newType;
}

bool Block::IsAir() const
{
    return type == BlockType::Air;
}

bool Block::IsSolid() const
{
    return
        type != BlockType::Air &&
        type != BlockType::Water;
}

bool Block::IsTransparent() const
{
    return
        type == BlockType::Air ||
        type == BlockType::Water ||
        type == BlockType::Leaves;
}

Color Block::GetColor() const
{
    switch (type)
    {
        case BlockType::Grass:
        {
            return Color{
                88,
                170,
                80,
                255
            };
        }

        case BlockType::Dirt:
        {
            return Color{
                130,
                88,
                55,
                255
            };
        }

        case BlockType::Stone:
        {
            return Color{
                125,
                130,
                140,
                255
            };
        }

        case BlockType::Wood:
        {
            return Color{
                115,
                78,
                45,
                255
            };
        }

        case BlockType::Leaves:
        {
            return Color{
                55,
                135,
                65,
                220
            };
        }

        case BlockType::Sand:
        {
            return Color{
                220,
                205,
                145,
                255
            };
        }

        case BlockType::Water:
        {
            return Color{
                55,
                135,
                210,
                170
            };
        }

        case BlockType::Air:
        default:
        {
            return BLANK;
        }
    }
}