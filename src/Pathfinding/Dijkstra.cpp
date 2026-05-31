#include "Dijkstra.h"

void Dijkstra::Init(Grid& grid)
{
    Reset();

    Node* start = grid.GetStartNode();

    if (!start)
    {
        m_Done = true;
        return;
    }

    start->g = 0.0f;

    m_OpenSet.push(start);
}

bool Dijkstra::Step(Grid& grid)
{
    if (m_Done || m_OpenSet.empty())
    {
        m_Done = true;
        return false;
    }

    Node* current = m_OpenSet.top();
    m_OpenSet.pop();

    if (current->overlay == OverlayType::Closed)
        return true;

    current->overlay = OverlayType::Closed;

    if (current->terrain == TerrainType::End)
    {
        ReconstructPath(current);

        m_Done = true;
        m_HasPath = true;

        return false;
    }

    static constexpr int dcol[4] = { 0, 0, -1, 1 };
    static constexpr int drow[4] = { -1, 1, 0, 0 };

    for (int i = 0; i < 4; ++i)
    {
        int nc = current->col + dcol[i];
        int nr = current->row + drow[i];

        if (!grid.InBounds(nc, nr))
        {
            continue;
        }

        Node& neighbor = grid.GetNode(nc, nr);

        if (neighbor.terrain == TerrainType::Wall)
        {
            continue;
        }

        float moveCost =Node::WeightFromTerrain(neighbor.terrain);

        float tentativeG =current->g + moveCost;

        bool notVisited =neighbor.overlay == OverlayType::None;

        if (notVisited || tentativeG < neighbor.g)
        {
            neighbor.g = tentativeG;
            neighbor.parent = current;

            if (neighbor.overlay != OverlayType::Closed)
            {
                if (neighbor.terrain != TerrainType::End)
                {
                    neighbor.overlay = OverlayType::Open;
                }

                m_OpenSet.push(&neighbor);
            }
        }
    }

    return true;
}

void Dijkstra::Reset()
{
    while (!m_OpenSet.empty())
    {
        m_OpenSet.pop();
    }

    m_Done = false;
    m_HasPath = false;
}

void Dijkstra::ReconstructPath(Node* end)
{
    Node* current = end->parent;

    while (current &&current->terrain != TerrainType::Start)
    {
        current->overlay = OverlayType::Path;
        current = current->parent;
    }
}