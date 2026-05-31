#pragma once

#include <vector>
#include "Node.h"
#include "Utils/Vec2.h"

struct GridCoord { int col, row; };

class Grid
{
public:
    Grid() = default;

    void Init(int cols, int rows, int cellSize);

    Node& GetNode(int col, int row);
    const Node& GetNode(int col, int row) const;

    Node* GetStartNode() { return m_Start; }
    const Node* GetStartNode() const { return m_Start; }
    Node* GetEndNode() { return m_End; }
    const Node* GetEndNode() const { return m_End; }

    Node& FindNode(TerrainType type);
    const Node& FindNode(TerrainType type) const;
    void UpdateStartEndNodes();

    bool InBounds(int col, int row) const;

    Vec2 NodeToWorld(int col, int row) const;
    GridCoord WorldToNode(Vec2 pos) const;

    void SetOffset(int x, int y);
    int GetOffsetX() const { return m_OffsetX; }
    int GetOffsetY() const { return m_OffsetY; }

    int GetCols() const { return m_Cols; }
    int GetRows() const { return m_Rows; }
    int GetCellSize() const { return m_CellSize; }

    void ClearOverlays();
    void ClearTerrain();
    void ClearTerrain(TerrainType type);


    void SetDefaultScenario();
    void Reset();

private:
    int m_Cols = 0;
    int m_Rows = 0;
    int m_CellSize = 0;

    int m_OffsetX = 0;
    int m_OffsetY = 0;

    std::vector<Node> m_Nodes;

    Node* m_Start = nullptr;
    Node* m_End = nullptr;
};