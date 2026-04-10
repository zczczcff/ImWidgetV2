// main.cpp - ImWidgetV2 功能演示程序
#include <iostream>
#include <GLFW/glfw3.h>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

#include "ImWidgetV2/ImWidgetV2.h"
#include "Core/Style/Style.h"
#include "Core/Animation/Animation.h"
#include "Core/Widgets/SButton.h"
#include "Core/Widgets/SText.h"
#include "Core/Widgets/SSlider.h"
#include "Core/Widgets/SImage.h"
#include "Core/Layout/SVerticalBox.h"
#include "Core/Layout/SHorizontalBox.h"
#include "Core/Layout/SCanvas.h"
#include "Tools/DebugTools.h"

using namespace ImWidgetV2;

// ============================================================================
// 演示程序
// ============================================================================
int main(int argc, char** argv)
{
    std::cout << "============================================" << std::endl;
    std::cout << "  ImWidgetV2 - UE Style Widget Library Demo  " << std::endl;
    std::cout << "  Version: " << IMWIDGETV2_VERSION_MAJOR << "."
              << IMWIDGETV2_VERSION_MINOR << "."
              << IMWIDGETV2_VERSION_PATCH << std::endl;
    std::cout << "============================================" << std::endl;

    // =========================================================================
    // 初始化 GLFW
    // =========================================================================
    if (!glfwInit())
    {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* Window = glfwCreateWindow(1280, 720, "ImWidgetV2 Demo", nullptr, nullptr);
    if (!Window)
    {
        std::cerr << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(Window);
    glfwSwapInterval(1);

    // =========================================================================
    // 初始化 ImGui
    // =========================================================================
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& IO = ImGui::GetIO();
    IO.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    ImGui::StyleColorsDark();

    ImGui_ImplGlfw_InitForOpenGL(Window, true);
    ImGui_ImplOpenGL3_Init("#version 330");

    // =========================================================================
    // 创建 Widgets
    // =========================================================================

    // 按钮
    SButton ClickButton;
    ClickButton.SetName("ClickButton");
    ClickButton.SetText("Click Me!");

    // 文本标签
    SText TitleText;
    TitleText.SetName("TitleText");
    TitleText.SetText("ImWidgetV2 Demo");
    TitleText.SetColor(FLinearColor::Cyan());

    SText ClickCountText;
    ClickCountText.SetName("ClickCountText");
    ClickCountText.SetText("Click count: 0");
    ClickCountText.SetColor(FLinearColor::White());

    // 滑动条
    SSlider VolumeSlider;
    VolumeSlider.SetName("VolumeSlider");
    VolumeSlider.SetRange(0.0f, 100.0f);
    VolumeSlider.SetValue(50.0f);

    SText VolumeText;
    VolumeText.SetName("VolumeText");
    VolumeText.SetText("Volume: 50%");
    VolumeText.SetColor(FLinearColor::Gray());

    // 状态文本
    SText StateText;
    StateText.SetName("StateText");
    StateText.SetText("State: Normal");
    StateText.SetColor(FLinearColor::Green());

    // 布局容器
    SVerticalBox MainLayout;
    MainLayout.SetName("MainLayout");

    SHorizontalBox ButtonRow;
    ButtonRow.SetName("ButtonRow");

    // =========================================================================
    // 动画系统
    // =========================================================================
    auto Animation = FAnimationManager::Get().CreateAnimation("DemoAnim");
    Animation->SetStartValue(1.0f);
    Animation->SetEndValue(1.5f);
    Animation->SetDuration(1.0f);
    Animation->SetLooping(true);
    FAnimationManager::Get().Play("DemoAnim");

    // 点击计数
    int ClickCount = 0;

    std::cout << "  Press ESC to exit                        " << std::endl;
    std::cout << "============================================" << std::endl;

    bool bRunning = true;
    float LastTime = 0.0f;

    while (bRunning && !glfwWindowShouldClose(Window))
    {
        glfwPollEvents();

        float CurrentTime = static_cast<float>(glfwGetTime());
        float DeltaTime = CurrentTime - LastTime;
        LastTime = CurrentTime;

        // 更新动画
        FAnimationManager::Get().Update(DeltaTime);
        float AnimValue = Animation->GetCurrentValue();

        // 开始 ImGui 帧
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        if (glfwGetKey(Window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        {
            bRunning = false;
        }

        // =========================================================================
        // 创建 Demo 窗口
        // =========================================================================
        {
            ImGui::SetNextWindowPos(ImVec2(50, 50), ImGuiCond_FirstUseEver);
            ImGui::SetNextWindowSize(ImVec2(450, 550), ImGuiCond_FirstUseEver);

            ImGui::Begin("ImWidgetV2 Widget Demo", nullptr,
                ImGuiWindowFlags_MenuBar | ImGuiWindowFlags_AlwaysAutoResize);

            // 菜单
            if (ImGui::BeginMenuBar())
            {
                if (ImGui::BeginMenu("File"))
                {
                    if (ImGui::MenuItem("Exit", "ESC"))
                        bRunning = false;
                    ImGui::EndMenu();
                }
                ImGui::EndMenuBar();
            }

            // 标题
            ImGui::SeparatorText("Widget Showcase");
            ImGui::Spacing();

            // SText 演示
            ImGui::TextColored(ImVec4(
                TitleText.GetColor().R,
                TitleText.GetColor().G,
                TitleText.GetColor().B,
                TitleText.GetColor().A),
                TitleText.GetText().c_str());

            ImGui::Spacing();
            ImGui::SeparatorText("SButton Demo:");

            // SButton 演示
            ImGui::PushID("ClickButton");
            if (ImGui::Button("Click Me!", ImVec2(120, 40)))
            {
                ClickCount++;
                ClickCountText.SetText("Click count: " + std::to_string(ClickCount));
                StateText.SetText("State: Pressed!");
                StateText.SetColor(FLinearColor(1.0f, 1.0f, 0.0f, 1.0f)); // Yellow
            }
            ImGui::PopID();

            ImGui::SameLine();
            ImGui::Text("%s", ClickCountText.GetText().c_str());

            ImGui::Spacing();
            ImGui::TextColored(ImVec4(
                StateText.GetColor().R,
                StateText.GetColor().G,
                StateText.GetColor().B,
                StateText.GetColor().A),
                "%s", StateText.GetText().c_str());

            ImGui::Spacing();
            ImGui::SeparatorText("SSlider Demo:");

            // SSlider 演示
            float SliderValue = VolumeSlider.GetValue();
            if (ImGui::SliderFloat("Volume", &SliderValue,
                                   VolumeSlider.GetMin(), VolumeSlider.GetMax(), "%.0f"))
            {
                VolumeSlider.SetValue(SliderValue);
                VolumeText.SetText("Volume: " + std::to_string(static_cast<int>(SliderValue)) + "%");
            }
            ImGui::Text("%s", VolumeText.GetText().c_str());

            ImGui::Spacing();
            ImGui::SeparatorText("Animation System:");

            // 动画演示
            ImGui::Text("Animation Value: %.3f", AnimValue);
            ImGui::ProgressBar((AnimValue - 1.0f) / 0.5f, ImVec2(200, 20));

            ImGui::Spacing();
            ImGui::SeparatorText("Widget Info:");

            // Widget 信息
            FWidgetInfo BtnInfo = FWidgetReflector::Get().CollectWidgetInfo(&ClickButton);
            ImGui::Text("Button Name: %s", BtnInfo.Name.c_str());
            ImGui::Text("Type: %s", BtnInfo.TypeName.c_str());
            ImGui::Text("Visible: %s", BtnInfo.bIsVisible ? "Yes" : "No");
            ImGui::Text("Children: %d", BtnInfo.ChildCount);

            ImGui::Spacing();
            ImGui::SeparatorText("Performance:");

            FPerformanceProfiler::Get().RecordMetric("FrameTime", 1000.0f / IO.Framerate);
            ImGui::Text("FPS: %.1f", IO.Framerate);
            ImGui::Text("Frame Time: %.2f ms", 1000.0f / IO.Framerate);

            ImGui::End();
        }

        // =========================================================================
        // 渲染
        // =========================================================================
        ImGui::Render();

        int DisplayWidth, DisplayHeight;
        glfwGetFramebufferSize(Window, &DisplayWidth, &DisplayHeight);
        glViewport(0, 0, DisplayWidth, DisplayHeight);
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(Window);
    }

    // =========================================================================
    // 清理
    // =========================================================================
    FAnimationManager::Get().StopAll();
    FAnimationManager::Get().Clear();

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    glfwDestroyWindow(Window);
    glfwTerminate();

    std::cout << "Demo exited successfully." << std::endl;
    return 0;
}