// imgui_kit's tests with Dear ImGui's Test Engine: shared by the headless program and the visible one
#pragma once
struct ImGuiTestEngine;

// The kit's setup that the tests need, after ImGui::CreateContext() and before ImGuiTestEngine_Start(): the wheel
// session
void KitTestsSetup();

// Registers the tests, in the group "wheel"
void KitTestsRegister(ImGuiTestEngine* engine);
