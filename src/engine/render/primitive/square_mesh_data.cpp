#include "engine/render/primitive/square_mesh_data.h"

const VertexPosition SquareMeshData::vertices[4] =
{
    // Front
    {-0.5f,  0.0f,  -0.5f},
    { 0.5f,  0.0f,  -0.5f},
    {-0.5f,  0.0f,  0.5f},
    { 0.5f,  0.0f,  0.5f},
};

const std::uint16_t SquareMeshData::indices[8] =
{
    // Front
    0, 1, 2, 3,
    0, 2, 1, 3,
};