// main.cpp - 示例程序入口
#include <iostream>
#include <GLFW/glfw3.h>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

#include "ImWidgetV2/ImWidgetV2.h"

// 主循环
int main(int argc, char** argv)
{
    // 初始化 GLFW
    if (!glfwInit())
    {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        return -1;
    }

    // 配置 OpenGL 3.3
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // 创建窗口
    GLFWwindow* Window = glfwCreateWindow(1280, 720, "ImWidgetV2 Demo", nullptr, nullptr);
    if (!Window)
    {
        std::cerr << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(Window);
    glfwSwapInterval(1); // VSync

    // 初始化 ImGui
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& IO = ImGui::GetIO();
    IO.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

    // 设置 ImGui 样式
    ImGui::StyleColorsDark();

    // 初始化 OpenGL 后端
    ImGui_ImplGlfw_InitForOpenGL(Window, true);
    ImGui_ImplOpenGL3_Init("#version 330");

    // 应用配置
    ImWidgetV2::FAppConfig Config;
    Config.WindowTitle = "ImWidgetV2 Demo - UE Style!";
    Config.bEnableDebugTools = true;
    Config.bEnablePerformanceProfiler = true;

    std::cout << "============================================" << std::endl;
    std::cout << "  ImWidgetV2 - UE Style Widget Library      " << std::endl;
    std::cout << "  Version: " << IMWIDGETV2_VERSION_MAJOR << "." << IMWIDGETV2_VERSION_MINOR << "." << IMWIDGETV2_VERSION_PATCH << std::endl;
    std::cout << "============================================" << std::endl;
    std::cout << "  Press ESC to exit                        " << std::endl;
    std::cout << "============================================" << std::endl;

    // 主循环
    bool bRunning = true;
    while (bRunning && !glfwWindowShouldClose(Window))
    {
        glfwPollEvents();

        // 开始 ImGui 帧
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        // 检查 ESC 按键
        if (glfwGetKey(Window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        {
            bRunning = false;
        }

        // 创建示例窗口
        {
            ImGui::Begin("ImWidgetV2 Demo Window", nullptr,
                ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_AlwaysAutoResize);

            ImGui::Text("Hello, UE Style!");
            ImGui::Separator();
            ImGui::Text("This is a prototype demonstration.");

            if (ImGui::Button("Click Me", ImVec2(120, 40)))
            {
                static int ClickCount = 0;
                ClickCount++;
                ImGui::Text("Button clicked %d times", ClickCount);
            }

            ImGui::SliderFloat("Volume", nullptr, 0.0f, 1.0f);

            ImGui::Separator();
            ImGui::Text("Application average %.3f ms/frame (%.1f FPS)",
                1000.0f / ImGui::GetIO().Framerate,
                ImGui::GetIO().Framerate);

            ImGui::End();
        }

        // 渲染
        ImGui::Render();
        int DisplayWidth, DisplayHeight;
        glfwGetFramebufferSize(Window, &DisplayWidth, &DisplayHeight);
        glViewport(0, 0, DisplayWidth, DisplayHeight);
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(Window);
    }

    // 清理
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    glfwDestroyWindow(Window);
    glfwTerminate();

    std::cout << "Demo exited successfully." << std::endl;
    return 0;
}
