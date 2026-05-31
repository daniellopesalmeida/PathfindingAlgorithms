#pragma once

#include "IPathfinder.h"
#include "Grid/Grid.h"
#include "Utils/CompareNodes.h"
#include <queue>
#include <vector>

class Dijkstra final : public IPathfinder
{
public:
    void Init(Grid& grid) override;
    bool Step(Grid& grid) override;
    void Reset() override;

    bool IsDone() const override { return m_Done; }
    bool HasPath() const override { return m_HasPath; }

private:
    void ReconstructPath(Node* end);

private:
    std::priority_queue<Node*,std::vector<Node*>,CompareG> m_OpenSet;

    bool m_Done = false;
    bool m_HasPath = false;
};