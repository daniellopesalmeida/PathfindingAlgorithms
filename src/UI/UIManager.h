#pragma once

#include <SDL3/SDL.h>
#include <functional>
#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_sdlrenderer3.h"
#include "Grid/Node.h"
#include "Utils/RunMode.h"

enum class AlgorithmType { BFS, DFS, Dijkstra, AStar, Greedy };

class UIManager
{
public:
    void Init(SDL_Window* window, SDL_Renderer* renderer);
    void Shutdown();
    void BeginFrame();
    void EndFrame(SDL_Renderer* renderer);
    void Draw(int windowWidth, int windowHeight);

    TerrainType GetSelectedTerrain() const { return m_SelectedTerrain; }
    float GetStepInterval() const { return m_StepInterval; }
    float GetPanelWidth() const { return m_PanelWidth; }

    void SetOnReset(std::function<void()> cb) { m_OnReset = cb; }
    void SetOnClear(std::function<void()> cb) { m_OnClear = cb; }
    void SetOnStart(std::function<void()> cb) { m_OnStart = cb; }
    void SetOnAlgorithmChanged(std::function<void(AlgorithmType)> cb) { m_OnAlgoChanged = cb; }
    void SetOnRunModeChanged(std::function<void(RunMode)> cb){m_OnRunModeChanged = cb;}
    RunMode GetRunMode() const { return m_SelectedRunMode; }

private:
    TerrainType m_SelectedTerrain = TerrainType::Start;
    AlgorithmType m_SelectedAlgo = AlgorithmType::BFS;
    RunMode m_SelectedRunMode = RunMode::Step;

    float m_StepInterval = 0.001f;
    float m_PanelWidth = 250.f;

    std::function<void()> m_OnReset;
    std::function<void()> m_OnClear;
    std::function<void()> m_OnStart;
    std::function<void(AlgorithmType)> m_OnAlgoChanged;
    std::function<void(RunMode)> m_OnRunModeChanged;
};