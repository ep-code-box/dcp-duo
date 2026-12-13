#ifdef __ANDROID__

// imgui's OpenGL backend built for the device's real OpenGL ES 3 (the bottom-screen dashboard), with its public names
// changed so it links beside the desktop-GL build the overlay uses.
#define IMGUI_IMPL_OPENGL_ES3
#define ImGui_ImplOpenGL3_Init ImGuiAndroidGles_Init
#define ImGui_ImplOpenGL3_InitLoader ImGuiAndroidGles_InitLoader
#define ImGui_ImplOpenGL3_Shutdown ImGuiAndroidGles_Shutdown
#define ImGui_ImplOpenGL3_NewFrame ImGuiAndroidGles_NewFrame
#define ImGui_ImplOpenGL3_RenderDrawData ImGuiAndroidGles_RenderDrawData
#define ImGui_ImplOpenGL3_CreateDeviceObjects ImGuiAndroidGles_CreateDeviceObjects
#define ImGui_ImplOpenGL3_DestroyDeviceObjects ImGuiAndroidGles_DestroyDeviceObjects
#define ImGui_ImplOpenGL3_UpdateTexture ImGuiAndroidGles_UpdateTexture

#include "imgui_impl_opengl3.cpp"

bool DcpDashGlInit() {
    return ImGui_ImplOpenGL3_Init("#version 300 es");
}
void DcpDashGlNewFrame() {
    ImGui_ImplOpenGL3_NewFrame();
}
void DcpDashGlRender(ImDrawData* data) {
    ImGui_ImplOpenGL3_RenderDrawData(data);
}

#endif
