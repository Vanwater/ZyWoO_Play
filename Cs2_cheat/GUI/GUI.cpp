#pragma execution_character_set("utf-8")
#define STB_IMAGE_IMPLEMENTATION
#include <Windows.h>
#include "stb_image.h"
#include <d3d11.h>
#include "../imgui_d11/imgui.h"
#include "./GUI.h"
#include <dxgi.h>
#include "../imgui_d11/imgui_impl_dx11.h"
#include <string>
#include <iostream>

#pragma comment(lib, "d3d11.lib")   
#pragma comment(lib, "dxgi.lib") 

extern ID3D11Device* g_pd3dDevice;
extern ID3D11DeviceContext* g_pd3dContext; 

static ID3D11ShaderResourceView* g_ImageSRV = nullptr;
static int g_ImageW = 0, g_ImageH = 0;
static bool g_ImageLoaded = false;
static char g_ImageErrorMsg[256] = { 0 }; 
static ImFont* g_MainFont = nullptr;
static bool g_RebuildFontsNeeded = false;
static bool g_ShowMenu = true;

static const ImWchar chinese_ranges[] = {
    0x0020, 0x00FF,
    0x2000, 0x206F,
    0x4E00, 0x9FFF,
    0xFF00, 0xFFEF,
    0,
};

bool LoadImageToImGui_DX11(
    const char* path,
    ID3D11ShaderResourceView** out_srv,
    int* out_width,
    int* out_height,
    ID3D11Device* pDevice)
{
    g_ImageErrorMsg[0] = 0;

    int channels;
   unsigned char* pixels = stbi_load(path, out_width, out_height, &channels, 4);
    if (!pixels) {
        return false;
    }

    D3D11_TEXTURE2D_DESC texDesc = {};
    texDesc.Width = *out_width;
    texDesc.Height = *out_height;
    texDesc.MipLevels = 1;
    texDesc.ArraySize = 1;
    texDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    texDesc.SampleDesc.Count = 1;
    texDesc.Usage = D3D11_USAGE_DEFAULT;
    texDesc.BindFlags = D3D11_BIND_SHADER_RESOURCE;

    D3D11_SUBRESOURCE_DATA subres = {};
    subres.pSysMem = pixels;
    subres.SysMemPitch = (*out_width) * 4;

    ID3D11Texture2D* pTexture = nullptr;
    HRESULT hr = pDevice->CreateTexture2D(&texDesc, &subres, &pTexture);
    stbi_image_free(pixels);
    if (FAILED(hr)) {
        sprintf_s(g_ImageErrorMsg, "创建纹理失败：0x%X", hr);
        return false;
    }

    D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc = {};
    srvDesc.Format = texDesc.Format;
    srvDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
    srvDesc.Texture2D.MipLevels = 1;

    hr = pDevice->CreateShaderResourceView(pTexture, &srvDesc, out_srv);
    pTexture->Release();

    if (FAILED(hr)) {
        sprintf_s(g_ImageErrorMsg, "创建SRV失败：0x%X", hr);
        return false;
    }

    return SUCCEEDED(hr);
}

void RebuildImGuiFonts() {
    ImGuiIO& io = ImGui::GetIO();
    io.Fonts->Clear();
    g_MainFont = io.Fonts->AddFontFromFileTTF("E:\\source\\repos\\Cs2_cheat\\Cs2_cheat\\TTF\\msyhl.ttc", 20.0f, nullptr, chinese_ranges);
    if (!g_MainFont) {
        g_MainFont = io.Fonts->AddFontDefault();
    }

    io.Fonts->Build();
    ImGui_ImplDX11_InvalidateDeviceObjects();
    ImGui_ImplDX11_CreateDeviceObjects();
    g_RebuildFontsNeeded = false;
}

void ReleaseImageResource() {
    if (g_ImageSRV) {
        g_ImageSRV->Release();
        g_ImageSRV = nullptr;
    }
    g_ImageLoaded = false;
    g_ImageW = 0;
    g_ImageH = 0;
    g_ImageErrorMsg[0] = 0;
}
void OpenWebPage(const char* url) {
    HINSTANCE result = ShellExecuteA(NULL, "open", url, NULL, NULL, SW_SHOWNORMAL);
}
void Draw_Menu() {
    ImGuiIO& io = ImGui::GetIO();
    if (!g_MainFont || g_RebuildFontsNeeded) {
        RebuildImGuiFonts();
    }
    ImGui::PushFont(g_MainFont);
    ImGui::SetNextWindowSize(ImVec2(600, 500), ImGuiCond_Once);
    if (ImGui::IsKeyPressed(ImGuiKey_Home)) {
        g_ShowMenu = !g_ShowMenu;
        if (g_ShowMenu) {
            ShowCursor(TRUE);
            io.ConfigFlags &= ~(ImGuiConfigFlags_NoMouse | ImGuiConfigFlags_NoMouseCursorChange);
            io.MouseDrawCursor = true;
            io.WantCaptureMouse = true;
        }
        else {
            ShowCursor(FALSE);
            io.ConfigFlags |= ImGuiConfigFlags_NoMouse | ImGuiConfigFlags_NoMouseCursorChange;
            io.MouseDrawCursor = false;
            io.WantCaptureMouse = false;
        }
    }

    if (!g_ImageLoaded && g_pd3dDevice) {
        bool loadSuccess = LoadImageToImGui_DX11(
            "E:\\source\\repos\\Cs2_cheat\\Cs2_cheat\\Images\\Intro.png",
            &g_ImageSRV,
            &g_ImageW,
            &g_ImageH,
            g_pd3dDevice
        );
        g_ImageLoaded = loadSuccess;
    }

    if (g_ShowMenu) {
        static int selected_tab = 0;

        ImGui::Begin("大国重器，科技强国——Vanwater V1.0.3", nullptr, ImGuiWindowFlags_NoCollapse);

        if (ImGui::BeginTabBar("Tabs")) {
            if (ImGui::BeginTabItem("简介")) {
                selected_tab = 0;
                ImGui::EndTabItem();
            }
            if (ImGui::BeginTabItem("扳机")) {
                selected_tab = 1;
                ImGui::EndTabItem();
            }
            if (ImGui::BeginTabItem("透视")) {
                selected_tab = 2;
                ImGui::EndTabItem();
            }
            
            if (ImGui::BeginTabItem("自瞄")) {
                selected_tab = 3;
                ImGui::EndTabItem();
            }
            if (ImGui::BeginTabItem("杂项")) {
                selected_tab = 4;
                ImGui::EndTabItem();
            }
            if (ImGui::BeginTabItem("碎碎念")) {
                selected_tab = 5;
                ImGui::EndTabItem();
            }
            ImGui::EndTabBar();
        }

        if (selected_tab == 0) {
            ImGui::SeparatorText("特此声明：本程序仅用于演示程序逆向工程");
            ImGui::Text("\t\t\t\t\t\t\t-大国重器颂-\n\t\t\t\t\t\t\t\t\tLBC\n\t\t\t 载物雄名震四方，中门惨吃鸟狙枪\n\t\t\t 若能用此修改器，对枪不中又何妨 \n\t\t\t 锁敌千里无虚发，穿烟透点似神光 \n\t\t\t 叱咤赛场创佳绩，威名万古永流芳");
            if (g_ImageSRV) {
                ImVec2 displaySize = ImVec2(g_ImageW * 0.5f, g_ImageH * 0.5f);
                ImVec2 uv0 = ImVec2(1, 0);
                ImVec2 uv1 = ImVec2(0, 1);
                ImGui::Image((ImTextureID)g_ImageSRV, displaySize, uv0, uv1);
            }
            if (ImGui::Button("去我的GitHub (:>) ")) {
                OpenWebPage("https://github.com/Vanwater/ZyWoO_Play");
            }
            ImGui::Text("https://github.com/Vanwater/ZyWoO_Play");
            
        }
        if (selected_tab == 1) {
                ImGui::Columns(2, nullptr, true);
                ImGui::Checkbox("森破同款自动扳机", &Cheat::Aim::AutoShoot);
                ImGui::SliderFloat("触发延迟", &Cheat::Aim::ShootingDelay, 0.1f, 200.0f, "%.1f", 0);
                ImGui::SliderFloat("射击延迟", &Cheat::Aim::ShootingGate, 0.1f, 200.0f, "%.1f", 0);
                ImGui::NextColumn();
                ImGui::Checkbox("自动急停(这个功能很垃圾)", &Cheat::Features::emergency_stop_enabled);
                ImGui::Columns(1);
            }
        if (selected_tab == 2) {
            ImGui::Columns(2, nullptr, true);
            ImGui::Text("画框");
            ImGui::Separator();
            ImGui::Checkbox("载物同款框", &Cheat::Visuals::box);
            ImGui::Checkbox("血量条", &Cheat::Visuals::healthBar);
            ImGui::Combo("血条位置", &Cheat::Visuals::healthBarPosition, "左侧\0底部\0");
            ImGui::ColorEdit4("血条颜色", (float*)&Cheat::Visuals::HealthColor);
            ImGui::Checkbox("变色方框（没毛用）", &Cheat::Visuals::ColorChange);
            ImGui::Checkbox("绘画骨骼", &Cheat::Visuals::Bones);
            if (Cheat::Visuals::Bones) {
                ImGui::ColorEdit4("骨骼颜色", (float*)&Cheat::Features::BoneColor);
                ImGui::Checkbox("绘画迪克", &Cheat::Visuals::DrawDick);
                if (Cheat::Visuals::DrawDick) {
                    ImGui::SliderFloat("迪克有多粗", &Cheat::Visuals::DickThick, 2.0f, 12.0f, "%.1f", 0);
                    ImGui::Checkbox("活塞运动", &Cheat::Visuals::Sex);
                    if (!Cheat::Visuals::Sex) {
                        ImGui::SliderFloat("迪克有多长", &Cheat::Visuals::DickLong, 2.0f, 12.0f, "%.1f", 0);
                    }
                    ImGui::ColorEdit4("迪克颜色", (float*)&Cheat::Features::DickColor);
                }
            }
            ImGui::NextColumn();
            ImGui::SliderFloat("边框大小", &Cheat::Visuals::BoxLineWidth, 0.1f, 3.0f, "%.1f", 0);
            ImGui::ColorEdit4("边框颜色", (float*)&Cheat::Features::EspColor);
            ImGui::ColorEdit4("文字颜色", (float*)&Cheat::Visuals::InfoColor);
            ImGui::Checkbox("血量", &Cheat::Visuals::HealthNumber);
            ImGui::Checkbox("距离", &Cheat::Visuals::Distance);
            ImGui::Checkbox("武器", &Cheat::Visuals::Weapon);
            ImGui::Columns(1);
        }
        if (selected_tab == 3) {
            ImGui::Checkbox("连跳(失败的时好时坏)", &Cheat::Features::bhop);
            ImGui::Checkbox("第三人称(完全失败,更新后发现地址已经完全变了)", &Cheat::Features::ThirdPerson);
            ImGui::Separator();
            ImGui::Checkbox("雷达图", &Cheat::Features::radar);
            ImGui::SliderFloat("雷达图大小", &Cheat::Features::radarSize, 100.0f, 250.0f, 0);
            ImGui::SliderFloat("雷达范围", &Cheat::Features::radarMaxDistance, 35.0f, 75.0f, 0);
        }
        if (selected_tab == 4) {
            ImGui::Text("按下鼠标侧前键使用，没有的建议换鼠标");
            ImGui::Separator();
            ImGui::Checkbox("洞克的准星吸附", &Cheat::aimbot::enabled);
            ImGui::SliderFloat("吸附范围", &Cheat::aimbot::fov, 1.0f, 15.0f, 0);
            ImGui::Separator();
            ImGui::Checkbox("开启压枪", &Cheat::rcs::enabled);

        }
        if (selected_tab == 5) {
            ImGui::Text("提醒:希望你是真的在研究软件逆向工程");
            ImGui::Text("如果你执意在VAC下运行，那么天下没有不封的挂");
            ImGui::Text("封了不要哭哦，自己活该活该");
            ImGui::Text("杂鱼杂鱼杂鱼杂鱼 XD");
            ImGui::Text("更别找我麻烦哦");
            if (ImGui::Button("我已知晓")) {
                ImGui::Text("乖孩子!!!!");
            }
        }
        ImGui::End();
    }

    ImGui::PopFont();
}