#pragma once

//******************************************************************************//
// Includes to export															//
//******************************************************************************//
#include <Windows.h>
#define GLM_SWIZZLE
#include <iostream>
#include <vector>
#include <memory>
#include <utility>
#include <algorithm>
#include <functional>
#include <optional>
#include <string>
#include <vector>
#include <memory>
#include <algorithm>
#include <sstream>
#include <fstream>
#include <thread>
#include <ImGui/imgui_stdlib.h>
#include <ImGui/imgui.h>
#include <ImGui/imgui_impl_glfw.h>
#include <ImGui/imgui_impl_opengl3.h>
#include <ImGui/ImGuizmo.h>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <rapidjson/document.h>
#include <rapidjson/istreamwrapper.h>
#include "rapidjson/prettywriter.h"
#define GLM_FORCE_DEFAULT_ALIGNED_GENTYPES
#define GLM_FORCE_SIMD_AVX2
#define GLM_FORCE_SSE2
#include <glm/glm/glm.hpp>
#include <glm/glm/gtc/matrix_transform.hpp>
#include <glm/glm/gtc/type_ptr.hpp>
#include <MagicEnum/magic_enum.hpp>
#include "MemoryInterface.h"

struct traced_new_tag_t {};
constexpr traced_new_tag_t traced_new_tag;


