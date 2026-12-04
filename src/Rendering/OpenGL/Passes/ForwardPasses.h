#pragma once
#include "Rendering/OpenGL/RendererCore.h"
#include "Rendering/OpenGL/Framebuffer.h"
#include "Rendering/OpenGL/ShaderProgram.h"
#include "Rendering/OpenGL/Mesh/Mesh.h"
#include "Rendering/OpenGL/Camera.h"

void ForwardPass(Framebuffer& writeBuffer, const Mesh** meshBuffer, uint32_t meshCount, ShaderProgram& shader, const Camera* camera);
