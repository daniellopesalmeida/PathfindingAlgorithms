#pragma once

#include <SDL3/SDL.h>
#include "Grid/Grid.h"
#include "imgui.h"

class GridRenderer
{
public:
    void Draw(SDL_Renderer* renderer, const Grid& grid);

private:
    void DrawNode(SDL_Renderer* renderer, const Node& node, const Grid& grid);
    void DrawOverlay(SDL_Renderer* renderer, const Node& node, SDL_FRect rect);
    void DrawWeightText(const Node& node, const SDL_FRect& rect);

    void SetTerrainColor(SDL_Renderer* renderer, TerrainType type);

    bool ShowWeights = true;
};