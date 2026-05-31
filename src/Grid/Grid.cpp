#include "Grid.h"
#include <algorithm>

void Grid::Init(int cols, int rows, int cellSize)
{
    m_Cols = cols;
    m_Rows = rows;
    m_CellSize = cellSize;

    m_Nodes.resize(cols * rows);

    for (int r = 0; r < rows; r++)
    {
        for (int c = 0; c < cols; c++)
        {
            Node& n = m_Nodes[r * cols + c];
            n.col = c;
            n.row = r;
            n.terrain = TerrainType::Empty;
            n.overlay = OverlayType::None;
            n.parent = nullptr;
        }
    }
}

Node& Grid::GetNode(int col, int row)
{
    return m_Nodes[row * m_Cols + col];
}

const Node& Grid::GetNode(int col, int row) const
{
    return m_Nodes[row * m_Cols + col];
}

Node& Grid::FindNode(TerrainType type)
{
    for (auto& node : m_Nodes)
    {
        if (node.terrain == type)
            return node;
    }

    //just return first node
    return m_Nodes[0];
}

const Node& Grid::FindNode(TerrainType type) const
{
    for (const auto& node : m_Nodes)
    {
        if (node.terrain == type)
            return node;
    }

    return m_Nodes[0];
}

void Grid::UpdateStartEndNodes()
{
    m_Start = nullptr;
    m_End = nullptr;

    for (auto& n : m_Nodes)
    {
        if (n.terrain == TerrainType::Start)
            m_Start = &n;

        if (n.terrain == TerrainType::End)
            m_End = &n;
    }
}

bool Grid::InBounds(int col, int row) const
{
    return col >= 0 && col < m_Cols &&
        row >= 0 && row < m_Rows;
}

Vec2 Grid::NodeToWorld(int col, int row) const
{
    return {
        (float)(m_OffsetX + col * m_CellSize),
        (float)(m_OffsetY + row * m_CellSize)
    };
}

GridCoord Grid::WorldToNode(Vec2 pos) const
{
    int col = (int)((pos.x - m_OffsetX) / m_CellSize);
    int row = (int)((pos.y - m_OffsetY) / m_CellSize);

    col = std::clamp(col, 0, m_Cols - 1);
    row = std::clamp(row, 0, m_Rows - 1);

    return { col, row };
}

void Grid::SetOffset(int x, int y)
{
    m_OffsetX = x;
    m_OffsetY = y;
}

void Grid::ClearOverlays()
{
    for (auto& n : m_Nodes)
        n.overlay = OverlayType::None;
}

void Grid::ClearTerrain()
{
    for (auto& n : m_Nodes)
        n.terrain = TerrainType::Empty;
}

void Grid::ClearTerrain(TerrainType type)
{
    for (auto& node : m_Nodes)
    {
        if (node.terrain == type)
        {
            node.terrain = TerrainType::Empty;
        }
    }
}

void Grid::Reset()
{
    ClearOverlays();

    for (auto& n : m_Nodes)
    {
        n.g = n.h = n.f = 0;
        n.parent = nullptr;
    }
    UpdateStartEndNodes();
}

void Grid::SetDefaultScenario()
{
    ClearTerrain();
    ClearOverlays();

    int midR = m_Rows / 2;
    int midC = m_Cols / 2;

    GetNode(midC - 10, midR).terrain = TerrainType::Start;
    GetNode(midC + 10, midR).terrain = TerrainType::End;

    GetNode(midC, midR).terrain = TerrainType::Wall;
    GetNode(midC + 1, midR).terrain = TerrainType::Wall;
    GetNode(midC + 2, midR).terrain = TerrainType::Wall;

    UpdateStartEndNodes();
}