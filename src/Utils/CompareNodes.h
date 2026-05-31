#pragma once
struct CompareG
{
    bool operator()(const Node* a, const Node* b) const
    {
        return a->g > b->g;
    }
};

struct CompareF
{
    bool operator()(const Node* a, const Node* b) const
    {
        return a->f > b->f;
    }
};

struct CompareH
{
    bool operator()(const Node* a, const Node* b) const
    {
        return a->h > b->h;
    }
};