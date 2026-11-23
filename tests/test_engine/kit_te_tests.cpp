// imgui_kit's tests with Dear ImGui's Test Engine: the wheel session, driven as a user would.
#define IMGUI_DEFINE_MATH_OPERATORS
#include "kit_te_tests.h"
#include "imgui_kit.h"
#include "imgui.h"
#include "imgui_internal.h"
#include "imgui_te_context.h"
#include "imgui_te_engine.h"
#include <math.h>
#include <string.h>

namespace
{
    // The lab: a window of lines, with an item that zooms with the wheel
    const char* k_lab = "Wheel lab";
    const ImVec2 k_lab_pos(20.f, 20.f);  // the window is pinned there

    struct Lab
    {
        float zoom = 1.f;
        bool reset_scroll = true;
        float scrollY = 0.f;
    };
    Lab g_lab;

    void LabGui()
    {
        ImGui::SetNextWindowPos(k_lab_pos, ImGuiCond_Always);
        ImGui::SetNextWindowSize(ImVec2(420.f, 420.f), ImGuiCond_Always);
        ImGui::Begin(k_lab, nullptr, ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoCollapse);
        if (g_lab.reset_scroll)
        {
            ImGui::SetScrollY(0.f);
            g_lab.reset_scroll = false;
        }
        for (int i = 0; i < 16; i++)
            ImGui::Text("Line %d", i);
        // An item that zooms with the wheel, with Dear ImGui's idiom: it claims the wheel while hovered
        ImGui::Button("Zoomable (the wheel zooms it)", ImVec2(-FLT_MIN, 150.f));
        if (ImGui::SetItemKeyOwner(ImGuiKey_MouseWheelY) && ImGui::GetIO().MouseWheel != 0.f)
            g_lab.zoom *= powf(1.1f, ImGui::GetIO().MouseWheel);
        for (int i = 16; i < 80; i++)
            ImGui::Text("Line %d", i);
        g_lab.scrollY = ImGui::GetScrollY();
        ImGui::End();
    }

    // Each test starts from the same lab: what moves on its own stops, then the scroll and the values go back to their
    // start
    void ResetLab(ImGuiTestContext* ctx)
    {
        ctx->SleepNoSkip(2.f, 1.f / 60.f);
        g_lab = Lab();
        ctx->Yield(2);
        ctx->SetRef(k_lab);
    }
}  // namespace

void KitTestsSetup()
{
    ImGuiKit::SetupWheelSession();
}

void KitTestsRegister(ImGuiTestEngine* engine)
{
    ImGuiTest* t = nullptr;

    // A wheel that scrolls the page keeps scrolling it when the zoomable item comes under the still mouse: the item
    // does not zoom. Once the session ended, a wheel that starts on the item zooms it.
    t = IM_REGISTER_TEST(engine, "wheel", "session_keeps_the_page");
    t->GuiFunc = [](ImGuiTestContext*) { LabGui(); };
    t->TestFunc = [](ImGuiTestContext* ctx) {
        ResetLab(ctx);
        ctx->UiContext->IO.AddMouseSourceEvent(ImGuiMouseSource_Mouse);
        ImGuiTestItemInfo zoomable = ctx->ItemInfo("Zoomable (the wheel zooms it)");
        ctx->MouseMoveToPos(ImVec2(zoomable.RectFull.GetCenter().x, zoomable.RectFull.Min.y - 30.f));
        for (int i = 0; i < 4; i++)
        {
            ctx->MouseWheelY(-1.f);
            ctx->Yield(2);
        }
        IM_CHECK_GT(g_lab.scrollY, 0.f);
        IM_CHECK_EQ(g_lab.zoom, 1.f);
        ctx->SleepNoSkip(1.f, 1.f / 60.f);  // the session ends (0.7 s)
        ctx->MouseMoveToPos(ctx->ItemInfo("Zoomable (the wheel zooms it)").RectFull.GetCenter());
        const float scrolled = g_lab.scrollY;
        ctx->MouseWheelY(1.f);
        ctx->Yield(2);
        IM_CHECK_GT(g_lab.zoom, 1.f);
        IM_CHECK_EQ(g_lab.scrollY, scrolled);
    };
}
