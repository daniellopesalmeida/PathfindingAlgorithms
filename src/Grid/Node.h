#pragma once
#include <cfloat>

enum class TerrainType
{
    Empty,
    Wall,
    Mud,
    Water,
    Road,
    Start,
    End
};

enum class OverlayType
{
    None,
    Open,
    Closed,
    Path
};

struct Node
{
    int col = 0;
    int row = 0;

    TerrainType terrain = TerrainType::Empty;
    OverlayType overlay = OverlayType::None;

    float g = 0.0f;
    float h = 0.0f;
    float f = 0.0f;

    Node* parent = nullptr;

    static float WeightFromTerrain(TerrainType t)
    {
        switch (t)
        {
        case TerrainType::Start: return 0.f;
        case TerrainType::Empty: return 2.f;
        case TerrainType::Road:  return 1.f;
        case TerrainType::Mud:   return 5.f;
        case TerrainType::Water: return 10.f;
        case TerrainType::Wall:  return INFINITY;
        default: return 2.0f;
        }
    }
};