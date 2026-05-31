#pragma once
#include <vector>
#include "Grid/Grid.h"

class IPathfinder
{
public:
    virtual ~IPathfinder() = default;

    virtual void Init(Grid& grid) = 0;
    virtual bool Step(Grid& grid) = 0;
    virtual void Reset() = 0;
    virtual bool IsDone()  const = 0;
    virtual bool HasPath() const = 0;
};