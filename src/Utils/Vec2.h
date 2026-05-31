#pragma once
#include <SDL3/SDL.h>
#include <cmath>
#include <SDL3/SDL_rect.h>

struct Vec2
{
    float x = 0, y = 0;

    Vec2() = default;
    Vec2(float x, float y) : x(x), y(y) {}

    Vec2  operator+(const Vec2& o) const { return { x + o.x, y + o.y }; }
    Vec2  operator-(const Vec2& o) const { return { x - o.x, y - o.y }; }
    Vec2  operator*(float s) const { return { x * s,   y * s }; }
    Vec2  operator/(float s) const { return { x / s,   y / s }; }
    Vec2& operator+=(const Vec2& o) { x += o.x; y += o.y; return *this; }
    Vec2& operator-=(const Vec2& o) { x -= o.x; y -= o.y; return *this; }
    Vec2& operator*=(float s) { x *= s;   y *= s;   return *this; }

    float Length() const { return std::sqrt(x * x + y * y); }
    float LengthSq() const { return x * x + y * y; }
    Vec2  Normalized() const { float l = Length(); return l > 0 ? *this / l : Vec2{}; }
    float Dot(const Vec2& o) const { return x * o.x + y * o.y; }

    //convert to SDL
    SDL_FPoint ToSDL() const { return { x, y }; }
    Vec2(const SDL_FPoint& p) : x(p.x), y(p.y) {}
   
};