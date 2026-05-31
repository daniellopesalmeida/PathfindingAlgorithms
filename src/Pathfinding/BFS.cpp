#include "BFS.h"

void BFS::Init(Grid& grid)
{
    Reset();

    Node* start = grid.GetStartNode();

    if (!start)
        return;

    start->parent = nullptr;
    m_Frontier.push(start);
}

bool BFS::Step(Grid& grid)
{
    if (m_Done || m_Frontier.empty())
    {
        m_Done = true;
        return false;
    }

    Node* current = m_Frontier.front();
    m_Frontier.pop();

    if (current->terrain != TerrainType::Start)
        current->overlay = OverlayType::Closed;

    const int dcol[4] = { 0, 0, -1, 1 };
    const int drow[4] = { -1, 1, 0, 0 };

    for (int i = 0; i < 4; i++)
    {
        int nc = current->col + dcol[i];
        int nr = current->row + drow[i];

        if (!grid.InBounds(nc, nr))
            continue;

        Node& neighbor = grid.GetNode(nc, nr);

        if (neighbor.terrain == TerrainType::Wall)
            continue;

        if (neighbor.overlay == OverlayType::Closed)
            continue;

        if (neighbor.overlay == OverlayType::Open)
            continue;

        neighbor.parent = current;

        if (neighbor.terrain == TerrainType::End)
        {
            ReconstructPath(&neighbor);
            m_Done = true;
            m_HasPath = true;
            return false;
        }

        neighbor.overlay = OverlayType::Open;
        m_Frontier.push(&neighbor);
    }

    return true;
}

void BFS::ReconstructPath(Node* end)
{
    Node* current = end->parent;

    while (current && current->terrain != TerrainType::Start)
    {
        current->overlay = OverlayType::Path;
        current = current->parent;
    }
}

void BFS::Reset()
{
    std::queue<Node*> empty;
    std::swap(m_Frontier, empty);

    m_Done = false;
    m_HasPath = false;
}