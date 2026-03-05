#include <Windows.h>
#include <d3d11.h>
#include "../cs2_dumper/offsets.hpp"
#include "../cs2_dumper/client_dll.hpp"
#include "../minhook_debug_x64/include/MinHook.h"
#include "../imgui_d11/imgui.h"
#include "../imgui_d11/imgui_impl_dx11.h"
#include "../imgui_d11/imgui_impl_win32.h"
#include <thread>
#include "../GUI/GUI.h"
#include <dxgi.h>
#include "../Feature/Esp.h"
#include "../Feature/AutoShoot.h"
#include "../Feature/bhop.h"
#pragma comment(lib, "d3d11.lib")   
#pragma comment(lib, "dxgi.lib") 
ID3D11Device* g_pd3dDevice = nullptr;
IDXGISwapChain* g_pSwapChain = nullptr;
ID3D11DeviceContext* g_pd3dContext = nullptr;
ID3D11RenderTargetView* view = nullptr;
HWND g_hwnd = nullptr;
void* origin_present = nullptr;

using Present = HRESULT(__stdcall*)(IDXGISwapChain*, UINT, UINT);



WNDPROC origin_wndProc;

extern LRESULT ImGui_ImplWin32_WndProcHandler(HWND, UINT, WPARAM, LPARAM);

LRESULT __stdcall WndProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
	if (ImGui_ImplWin32_WndProcHandler(hwnd, uMsg, wParam, lParam)) { return true; }
	return CallWindowProc(origin_wndProc, hwnd, uMsg, wParam, lParam);
}

bool inited = false;

long __stdcall my_present(IDXGISwapChain* _this, UINT a, UINT b) {

	if (!inited) {
		_this->GetDevice(__uuidof(ID3D11Device), (void**)&g_pd3dDevice);
		g_pd3dDevice->GetImmediateContext(&g_pd3dContext);

		DXGI_SWAP_CHAIN_DESC sd;
		_this->GetDesc(&sd);
		g_hwnd = sd.OutputWindow;

		ID3D11Texture2D* buf{};
		_this->GetBuffer(0, __uuidof(ID3D11Texture2D), (void**)&buf);
		g_pd3dDevice->CreateRenderTargetView(buf, nullptr, &view);
		buf->Release();

		origin_wndProc = (WNDPROC)SetWindowLongPtr(g_hwnd, GWLP_WNDPROC, (LONG_PTR)WndProc);

		ImGui::CreateContext();
		ImGui_ImplWin32_Init(g_hwnd);
		ImGui_ImplDX11_Init(g_pd3dDevice, g_pd3dContext);
		inited = true;
	}


	ImGui_ImplDX11_NewFrame();
	ImGui_ImplWin32_NewFrame();

	ImGui::NewFrame();

	Draw_Menu();
	Draw_Esp();
	ImGui::EndFrame();

	ImGui::Render();
	g_pd3dContext->OMSetRenderTargets(1, &view, nullptr);
	ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());


	return ((Present)origin_present)(_this, a, b);
}

static bool(__fastcall* fnOriginalCreateMove)(void*, int, CUserCMD*) = nullptr;
static bool __fastcall hkCreateMove(void* pCSGOInput, int nSlot, CUserCMD* pcmd){
	bool bResult = fnOriginalCreateMove(pCSGOInput, nSlot, pcmd);
	bhop(pcmd);
	return bResult;
}


DWORD Create(void*) {
	//AllocConsole();
	//FILE* file = NULL;
	//freopen_s(&file, "CONOUT$", "w+", stdout);
	const unsigned level_count = 2;
	D3D_FEATURE_LEVEL levels[level_count] = { D3D_FEATURE_LEVEL_11_0, D3D_FEATURE_LEVEL_10_0 };
	DXGI_SWAP_CHAIN_DESC sd{};
	sd.BufferCount = 1;
	sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
	sd.OutputWindow = GetForegroundWindow();
	sd.SampleDesc.Count = 1;
	sd.Windowed = true;
	sd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;
	auto hr = D3D11CreateDeviceAndSwapChain(
		nullptr,
		D3D_DRIVER_TYPE_HARDWARE,
		nullptr,
		0,
		levels,
		level_count,
		D3D11_SDK_VERSION,
		&sd,
		&g_pSwapChain,
		&g_pd3dDevice,
		nullptr,
		nullptr);

	if (g_pSwapChain) {
		auto vtable_ptr = (void***)(g_pSwapChain);
		auto vtable = *vtable_ptr;
		auto present = vtable[8];
		MH_Initialize();
		MH_CreateHook(present, my_present, &origin_present);
		MH_EnableHook(present);
		g_pd3dDevice->Release();
		g_pSwapChain->Release();
	}
	/*
	
	
	const auto client = reinterpret_cast<uintptr_t>(GetModuleHandle(L"client.dll"));
	void* pCSGOInput = reinterpret_cast<void*>(client + cs2_dumper::offsets::client_dll::dwCSGOInput);
	void* pfnCreateMove = (*reinterpret_cast<void***>(pCSGOInput))[5];
	MH_CreateHook(pfnCreateMove, hkCreateMove, reinterpret_cast<void**>(&fnOriginalCreateMove));
	MH_EnableHook(pfnCreateMove);
	
	2026.2.27 16：34 发现钩子创建的很1是失败1，完全失败彻底失败！！！
	
	*/
	
	return 0;
}




BOOL WINAPI DllMain(HMODULE hModule, DWORD reason, LPVOID lPVOID) {
	if (reason == 1) {
		CreateThread(NULL,0, Create, NULL, 0, NULL);
		Sleep(2000);
		CreateThread(NULL,0, AutoShoot, NULL, 0, NULL);
	}
	else if (reason == DLL_PROCESS_DETACH) {
		ImGui_ImplDX11_Shutdown();
		ImGui_ImplWin32_Shutdown();
		ImGui::DestroyContext();
	}
	return TRUE;
}