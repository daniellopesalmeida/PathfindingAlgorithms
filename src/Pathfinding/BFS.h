#pragma once

#include <queue>
#include "Pathfinding/IPathfinder.h"

class BFS : public IPathfinder
{
public:
    void Init(Grid& grid) override;
    bool Step(Grid& grid) override;
    void Reset() override;

    bool IsDone() const override { return m_Done; }
    bool HasPath() const override { return m_HasPath; }

private:
    std::queue<Node*> m_Frontier;

    bool m_Done = false;
    bool m_HasPath = false;

    void ReconstructPath(Node* end);
};