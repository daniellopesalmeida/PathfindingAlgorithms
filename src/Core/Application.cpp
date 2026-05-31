#include "Application.h"
#include <SDL3/SDL.h>
#include <Utils/Logger.h>
#include <Pathfinding/BFS.h>
#include "Grid/Node.h"
#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include <Pathfinding/Dijkstra.h>

Application::Application(): m_RunMode(RunMode::Step)
{
}
Application::~Application() 
{
}

void Application::Init()
{
    SDL_Init(SDL_INIT_VIDEO);

    m_Window = SDL_CreateWindow("Pathfinding Visualizer", 1280, 720, 0);

    if (!m_Window)
        Logger::Warn(SDL_GetError());

    m_Renderer = SDL_CreateRenderer(m_Window, NULL);

    if (!m_Renderer)
        Logger::Warn(SDL_GetError());

    SDL_SetRenderVSync(m_Renderer, 1);

    m_LastFrameTime = SDL_GetTicks();

    // ---------------- GRID ----------------
    const int padding = 10;
    float panelWidth = m_UI.GetPanelWidth();

    m_Grid.Init(54, 34, 20);
    m_Grid.SetOffset((int)(panelWidth + padding), padding);
    m_Grid.SetDefaultScenario();
    

    // ---------------- PATHFINDER ----------------
    m_Pathfinder = std::make_unique<BFS>();
    m_Pathfinder->Init(m_Grid);

    // ---------------- UI ----------------
    m_UI.Init(m_Window, m_Renderer);

    m_UI.SetOnReset([this]()
        {
            m_Grid.Reset();
            m_Grid.ClearOverlays();
            m_Grid.SetDefaultScenario();
            m_Pathfinder->Reset();
            m_Pathfinder->Init(m_Grid);
            m_IsRunning = false;
        });

    m_UI.SetOnClear([this]()
        {
            m_Grid.Reset();
            m_Grid.ClearOverlays();
            m_Pathfinder->Reset();
            m_IsRunning = false;
        });

    m_UI.SetOnStart([this]()
        {
            m_Grid.Reset();
            m_Grid.ClearOverlays();
            m_Pathfinder->Reset();
            m_Pathfinder->Init(m_Grid);
            m_IsRunning = true;
        });

    m_UI.SetOnAlgorithmChanged([this](AlgorithmType type)
        {
            m_IsRunning = false;
            m_Grid.ClearOverlays();

            switch (type)
            {
            case AlgorithmType::BFS:
                m_Pathfinder = std::make_unique<BFS>();
                break;
            case AlgorithmType::Dijkstra:
                m_Pathfinder = std::make_unique<Dijkstra>();
                break;
            default:
                break;
            }

            m_Pathfinder->Init(m_Grid);
        });
    m_UI.SetOnRunModeChanged([this](RunMode mode)
        {
            m_RunMode = mode;
        });

    Logger::Info("Init Application");
}

void Application::Run()
{
    Init();

    while (m_Running)
    {
        Uint64 now = SDL_GetTicks();
        float dt = (now - m_LastFrameTime) / 1000.0f;
        m_LastFrameTime = now;

        HandleEvents();
        Update(dt);

        BeginFrame();
        Render();
        EndFrame();
    }

    Shutdown();
}

void Application::HandleEvents()
{
    SDL_Event e;

    while (SDL_PollEvent(&e))
    {
        ImGui_ImplSDL3_ProcessEvent(&e);

        if (e.type == SDL_EVENT_QUIT)
            m_Running = false;

        if (ImGui::GetIO().WantCaptureMouse)
            continue;

        if (e.type == SDL_EVENT_MOUSE_BUTTON_DOWN || e.type == SDL_EVENT_MOUSE_MOTION)
        {
            bool leftHeld = SDL_GetMouseState(nullptr, nullptr) & SDL_BUTTON_LMASK;
            bool rightHeld = SDL_GetMouseState(nullptr, nullptr) & SDL_BUTTON_RMASK;

            if (!leftHeld && !rightHeld)
                continue;

            float x, y;
            SDL_GetMouseState(&x, &y);

            auto [col, row] = m_Grid.WorldToNode({ x, y });

            if (!m_Grid.InBounds(col, row))
                continue;

            Node& node = m_Grid.GetNode(col, row);

            // ---------------- EDIT ----------------
            if (leftHeld)
            {
                TerrainType selected = m_UI.GetSelectedTerrain();

                // ---------------- handle Start ----------------
                if (selected == TerrainType::Start)
                {
                    if (m_Grid.GetStartNode())
                        m_Grid.GetStartNode()->terrain = TerrainType::Empty;
                }

                // ---------------- handle End ----------------
                if (selected == TerrainType::End)
                {
                    if (m_Grid.GetEndNode())
                        m_Grid.GetEndNode()->terrain = TerrainType::Empty;
                }

                node.terrain = selected;

                //refresh en/start pointers
                m_Grid.UpdateStartEndNodes();
            }
            else if (rightHeld)
            {
                node.terrain = TerrainType::Empty;
                node.overlay = OverlayType::None;

                m_Grid.UpdateStartEndNodes();
            }
        }
    }
}

void Application::Update(float dt)
{
    if (!m_IsRunning || !m_Pathfinder)
        return;

    if (m_Pathfinder->IsDone())
    {
        m_IsRunning = false;
        return;
    }

   //m_StepTimer += dt;
   //
   //if (m_StepTimer >= m_UI.GetStepInterval())
   //{
   //    m_StepTimer = 0.f;
   //
   //    if (!m_Pathfinder->Step(m_Grid))
   //        m_IsRunning = false;
   //}
    // ---------------- INSTANT MODE ----------------
    if (m_RunMode == RunMode::Instant)
    {
        while (!m_Pathfinder->IsDone())
        {
            if (!m_Pathfinder->Step(m_Grid))
            {
                m_IsRunning = false;
                return;
            }
        }

        m_IsRunning = false;
        return;
    }

    // ---------------- STEP MODE ----------------
    m_Pathfinder->Step(m_Grid);
}

void Application::Render()
{
    m_GridRenderer.Draw(m_Renderer, m_Grid);
    m_UI.Draw(1280, 720);
}

void Application::BeginFrame()
{
    SDL_SetRenderDrawColor(m_Renderer, 20, 20, 20, 255);
    SDL_RenderClear(m_Renderer);

    m_UI.BeginFrame();
}

void Application::EndFrame()
{
    m_UI.EndFrame(m_Renderer);
    SDL_RenderPresent(m_Renderer);
}

void Application::Shutdown()
{
    m_UI.Shutdown();

    SDL_DestroyRenderer(m_Renderer);
    SDL_DestroyWindow(m_Window);
    SDL_Quit();

    Logger::Info("Shutdown Application");
}