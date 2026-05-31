#pragma once
#include <SDL3/SDL.h>

namespace Colors
{
    inline constexpr SDL_Color Empty = { 40, 40, 40, 255 };
    inline constexpr SDL_Color Wall = { 20, 20, 20, 255 };
    inline constexpr SDL_Color Start = { 50, 200, 50, 255 };
    inline constexpr SDL_Color End = { 200, 50, 50, 255 };
    inline constexpr SDL_Color Open = { 50, 150, 200, 255 };
    inline constexpr SDL_Color Closed = { 100, 100, 180, 255 };
    inline constexpr SDL_Color Path = { 250, 200, 0, 255 };
}