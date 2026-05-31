#include "GridRenderer.h"
#include <string>

void GridRenderer::Draw(SDL_Renderer* renderer, const Grid& grid)
{
    for (int r = 0; r < grid.GetRows(); r++)
    {
        for (int c = 0; c < grid.GetCols(); c++)
        {
            DrawNode(renderer, grid.GetNode(c, r), grid);
        }
    }
}

void GridRenderer::DrawNode(SDL_Renderer* renderer, const Node& node, const Grid& grid)
{
    int size = grid.GetCellSize();

    float x = grid.GetOffsetX() + node.col * size;
    float y = grid.GetOffsetY() + node.row * size;

    SDL_FRect rect = {x + 1,y + 1,(float)size - 2,(float)size - 2};

    // ---------------- TERRAIN ----------------
    SetTerrainColor(renderer, node.terrain);
    SDL_RenderFillRect(renderer, &rect);

    if (ShowWeights)
    {
        DrawWeightText(node, rect);
    }

    // ---------------- OVERLAY ----------------
    DrawOverlay(renderer, node, rect);
}

void GridRenderer::DrawOverlay(SDL_Renderer* renderer, const Node& node, SDL_FRect rect)
{
    if (node.overlay == OverlayType::None)
        return;

    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

    switch (node.overlay)
    {
    case OverlayType::Open:
        SDL_SetRenderDrawColor(renderer, 100, 100, 100, 90);
        break;

    case OverlayType::Closed:
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 90);
        break;

    case OverlayType::Path:
        SDL_SetRenderDrawColor(renderer, 255, 200, 0, 200);
        break;
    }

    SDL_RenderFillRect(renderer, &rect);
}
void GridRenderer::DrawWeightText(const Node& node, const SDL_FRect& rect)
{
    float cost = Node::WeightFromTerrain(node.terrain);

    if (cost == INFINITY)
        return;

    std::string text = std::to_string((int)cost);

    ImVec2 textSize = ImGui::CalcTextSize(text.c_str());

    float x = rect.x + (rect.w - textSize.x) * 0.5f;
    float y = rect.y + (rect.h - textSize.y) * 0.5f;

    ImGui::GetBackgroundDrawList()->AddText(ImVec2(x, y),IM_COL32(0, 0, 0, 255),text.c_str());
}

void GridRenderer::SetTerrainColor(SDL_Renderer* renderer, TerrainType type)
{
    switch (type)
    {
    case TerrainType::Empty: SDL_SetRenderDrawColor(renderer, 200, 200, 200, 255); break;
    case TerrainType::Wall:  SDL_SetRenderDrawColor(renderer, 20, 20, 20, 255); break;
    case TerrainType::Mud:   SDL_SetRenderDrawColor(renderer, 139, 90, 43, 255); break;
    case TerrainType::Water: SDL_SetRenderDrawColor(renderer, 50, 100, 200, 255); break;
    case TerrainType::Road:  SDL_SetRenderDrawColor(renderer, 180, 180, 120, 255); break;
    case TerrainType::Start: SDL_SetRenderDrawColor(renderer, 50, 200, 50, 255); break;
    case TerrainType::End:   SDL_SetRenderDrawColor(renderer, 200, 50, 50, 255); break;
    }
}