#pragma once

#include <SDL3/SDL.h>
#include "UI/UIManager.h"
#include "Grid/Grid.h"
#include "Grid/GridRenderer.h"
#include <Pathfinding/IPathfinder.h>
#include <memory>
#include "Utils/RunMode.h"


class Application
{
public:
    Application();
    ~Application();

    void Run();

private:
    void Init();
    void HandleEvents();
    void Update(float dt);
    void Render();
    void Shutdown();

    void BeginFrame();
    void EndFrame();

private:
    bool m_Running = true;

    SDL_Window* m_Window = nullptr;
    SDL_Renderer* m_Renderer = nullptr;

    // Core systems
    UIManager m_UI;
    Grid m_Grid;
    GridRenderer m_GridRenderer;

    // Timing
    Uint64 m_LastFrameTime = 0;
    RunMode m_RunMode;

    // Simulation control
    bool m_IsRunning = false;
    float m_StepTimer = 0.f;

    // Pathfinder
    std::unique_ptr<IPathfinder> m_Pathfinder;
};