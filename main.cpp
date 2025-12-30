#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include "ImGuiControlPanel.h"

int main() {
    // تهيئة GLFW
    if (!glfwInit()) return -1;
    
    GLFWwindow* window = glfwCreateWindow(1280, 720, 
                                         "🎮 ESP Simulator - Educational Project", 
                                         NULL, NULL);
    if (!window) {
        glfwTerminate();
        return -1;
    }
    
    glfwMakeContextCurrent(window);
    glewInit();
    
    // تهيئة ImGui
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    
    // إعدادات الخط العربي (إذا كان مدعوماً)
    // io.Fonts->AddFontFromFileTTF("arial.ttf", 16);
    
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 130");
    
    // إنشاء لوحة التحكم
    EducationalESP::ControlPanel controlPanel;
    
    // الحلقة الرئيسية
    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        
        // بداية إطار ImGui
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();
        
        // عرض القائمة
        static bool showControlPanel = true;
        if (showControlPanel) {
            controlPanel.Render();
        }
        
        // عرض نافذة المساعدة
        static bool showHelp = false;
        if (showHelp) {
            ImGui::Begin("تعليمات", &showHelp);
            ImGui::Text("هذا مشروع تعليمي لمحاكاة أنظمة ESP");
            ImGui::Text("اضغط على INSERT لإظهار/إخفاء القائمة");
            ImGui::Text("F1: فتح ملف التعليمات");
            ImGui::Text("F2: حفظ الإعدادات");
            ImGui::End();
        }
        
        // التقديم
        ImGui::Render();
        int display_w, display_h;
        glfwGetFramebufferSize(window, &display_w, &display_h);
        glViewport(0, 0, display_w, display_h);
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        glfwSwapBuffers(window);
    }
    
    // التنظيف
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    
    glfwDestroyWindow(window);
    glfwTerminate();
    
    return 0;
}