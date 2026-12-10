#pragma once

#include <cstdint>

#include "engine/render/vertex.h"

struct SquareMeshData
{
    static const VertexPosition vertices[4];
    static const std::uint16_t indices[8];
};