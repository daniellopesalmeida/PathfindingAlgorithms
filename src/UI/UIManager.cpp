#include "UIManager.h"
#include "Utils/Logger.h"

void UIManager::Init(SDL_Window* window, SDL_Renderer* renderer)
{
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::StyleColorsDark();

    ImGui_ImplSDL3_InitForSDLRenderer(window, renderer);
    ImGui_ImplSDLRenderer3_Init(renderer);
}

void UIManager::Shutdown()
{
    ImGui_ImplSDLRenderer3_Shutdown();
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();
}

void UIManager::BeginFrame()
{
    ImGui_ImplSDLRenderer3_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();
}

void UIManager::EndFrame(SDL_Renderer* renderer)
{
    ImGui::Render();
    ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), renderer);
}

void UIManager::Draw(int windowWidth, int windowHeight)
{
    ImGui::SetNextWindowPos({ 0, 0 }, ImGuiCond_Always);
    ImGui::SetNextWindowSize({ m_PanelWidth, (float)windowHeight }, ImGuiCond_Always);

    ImGui::Begin("Controls", nullptr,
        ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoCollapse);

    // ---------------- TERRAIN ----------------
    const char* names[] = { "Empty","Wall","Mud","Water","Road","Start","End" };
    TerrainType values[] = {
        TerrainType::Empty,
        TerrainType::Wall,
        TerrainType::Mud,
        TerrainType::Water,
        TerrainType::Road,
        TerrainType::Start,
        TerrainType::End
    };

    int idx = (int)m_SelectedTerrain;

    if (ImGui::Combo("Terrain", &idx, names, 7))
        m_SelectedTerrain = values[idx];

    // ---------------- ALGORITHM ----------------
    const char* algoNames[] = { "BFS","DFS","Dijkstra","A*","Greedy" };
    int a = (int)m_SelectedAlgo;

    if (ImGui::Combo("Algorithm", &a, algoNames, 5))
    {
        m_SelectedAlgo = (AlgorithmType)a;
        if (m_OnAlgoChanged)
            m_OnAlgoChanged(m_SelectedAlgo);
    }

    const char* modeNames[] = { "Step", "Instant" };
    int currentMode = (int)m_SelectedRunMode;

    if (ImGui::Combo("Run Mode", &currentMode, modeNames, 2))
    {
        m_SelectedRunMode = (RunMode)currentMode;

        if (m_OnRunModeChanged)
            m_OnRunModeChanged(m_SelectedRunMode);
    }

    // ---------------- BUTTONS ----------------
    if (ImGui::Button("Start") && m_OnStart)
        m_OnStart();

    if (ImGui::Button("Reset") && m_OnReset)
        m_OnReset();

    if (ImGui::Button("Clear") && m_OnClear)
        m_OnClear();

    ImGui::SliderFloat("Speed", &m_StepInterval, 0.001f, 0.2f);

    ImGui::End();
}