#include "Application.hpp"
#include "Renderer.h"
#include "WndProc.h"
#include "imgui.h"
#include "imgui_impl_dx11.h"
#include "imgui_impl_win32.h"
#include <d3d11.h>
#include <tchar.h>

// 主代码
int main(int argc, char* argv[]) {
	// 创建应用程序窗口
	// ImGui_ImplWin32_EnableDpiAwareness();

	WNDCLASSEXW wc = {
		sizeof(wc),
		CS_CLASSDC,
		WndProc,
		0L,
		0L,
		GetModuleHandle(nullptr),
		nullptr,
		nullptr,
		nullptr,
		nullptr,
		L"ImGui Example",
		nullptr};

	RegisterClassEx(&wc);

	HWND hwnd = CreateWindow(
		wc.lpszClassName,
		_T("Dear ImGui DirectX11 示例"),
		WS_OVERLAPPEDWINDOW,
		100, 100, 1280, 800,
		nullptr,
		nullptr,
		wc.hInstance,
		nullptr);

	// 初始化 Direct3D
	if (!CreateDeviceD3D(hwnd)) {
		CleanupDeviceD3D();
		UnregisterClassW(wc.lpszClassName, wc.hInstance);
		return 1;
	}

	// 显示窗口
	ShowWindow(hwnd, SW_SHOW);
	UpdateWindow(hwnd);

	// ! 设置 Dear ImGui 上下文
	IMGUI_CHECKVERSION();

	ImGui::CreateContext();

	ImGuiIO& io = ImGui::GetIO();

	io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard; // 启用键盘控制
	io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;  // 启用游戏手柄控制

	// docking分支配置
	io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;	// 启用 Docking
	io.ConfigFlags |= ImGuiConfigFlags_ViewportsEnable; // 启用 Viewports
	io.ConfigViewportsNoAutoMerge = true;				// 浮窗口不自动合并

	// 设置 Dear ImGui 样式
	ImGui::StyleColorsDark();
	// ImGui::StyleColorsLight();

	// 设置平台/渲染器后端
	ImGui_ImplWin32_Init(hwnd);
	ImGui_ImplDX11_Init(g_pd3dDevice, g_pd3dDeviceContext);

	// 加载字体
	// - 如果没有加载字体，Dear ImGui 将使用默认字体。您还可以加载多个字体并使用
	// ImGui::PushFont()/PopFont() 来选择它们。
	// - AddFontFromFileTTF() 将返回
	// ImFont*，如果您需要在多个字体中选择，可以存储它。
	// - 如果文件无法加载，该函数将返回
	// nullptr。请在您的应用程序中处理这些错误（例如使用断言，或显示错误并退出）。
	// - 字体将在给定大小（带过采样）下被栅格化并存储到纹理中，当调用
	// ImFontAtlas::Build()/GetTexDataAsXXXX() 时，ImGui_ImplXXXX_NewFrame
	// 将在下面调用它。
	// - 在 imconfig 文件中使用 '#define IMGUI_ENABLE_FREETYPE' 以使用 Freetype
	// 进行更高质量的字体渲染。
	// - 阅读 'docs/FONTS.md' 获取更多说明和细节。
	// - 请记住，在 C/C++ 中，如果您想在字符串字面量中包含反斜杠 \，需要写双反斜杠
	// \\！ io.Fonts->AddFontDefault();
	// io.Fonts->AddFontFromFileTTF("c:\\Windows\\Fonts\\segoeui.ttf", 18.0f);
	// io.Fonts->AddFontFromFileTTF("../../misc/fonts/DroidSans.ttf", 16.0f);
	// io.Fonts->AddFontFromFileTTF("../../misc/fonts/Roboto-Medium.ttf", 16.0f);
	// io.Fonts->AddFontFromFileTTF("../../misc/fonts/Cousine-Regular.ttf", 15.0f);
	// ImFont* font =
	// io.Fonts->AddFontFromFileTTF("c:\\Windows\\Fonts\\ArialUni.ttf", 18.0f,
	// nullptr, io.Fonts->GetGlyphRangesJapanese()); IM_ASSERT(font != nullptr);

	// 我们的状态
	bool show_demo_window	 = true;
	bool show_another_window = false;
	ImVec4 clear_color		 = ImVec4(0.45f, 0.55f, 0.60f, 1.00f);

	// 主循环
	bool done				 = false; // 及时跳出循环, 提高性能
	while (!done) {
		// 轮询并处理消息（输入、窗口调整大小等）
		// 请参阅下面的 WndProc() 函数，了解我们如何将事件分派到 Win32 后端。
		MSG msg;
		while (PeekMessage(&msg, nullptr, 0U, 0U, PM_REMOVE)) {
			TranslateMessage(&msg);
			DispatchMessage(&msg);
			if (msg.message == WM_QUIT)
				done = true;
		}
		if (done)
			break;

		// 处理窗口最小化或屏幕锁定的情况
		if (g_SwapChainOccluded && g_pSwapChain->Present(0, DXGI_PRESENT_TEST) == DXGI_STATUS_OCCLUDED) {
			Sleep(10);
			continue;
		}
		g_SwapChainOccluded = false;

		// 处理窗口大小调整（我们不在 WM_SIZE 处理程序中直接调整大小）
		if (g_ResizeWidth != 0 && g_ResizeHeight != 0) {
			CleanupRenderTarget();
			g_pSwapChain->ResizeBuffers(0, g_ResizeWidth, g_ResizeHeight, DXGI_FORMAT_UNKNOWN, 0);
			g_ResizeWidth = g_ResizeHeight = 0;
			CreateRenderTarget();
		}

		// 开始 Dear ImGui 帧
		ImGui_ImplDX11_NewFrame();
		ImGui_ImplWin32_NewFrame();
		ImGui::NewFrame();

		// 渲染接口
		app::RenderUI();


		// 渲染
		ImGui::Render();
		const float clear_color_with_alpha[4] = {
			clear_color.x * clear_color.w, clear_color.y * clear_color.w,
			clear_color.z * clear_color.w, clear_color.w};

		g_pd3dDeviceContext->OMSetRenderTargets(1, &g_mainRenderTargetView, nullptr);
		g_pd3dDeviceContext->ClearRenderTargetView(g_mainRenderTargetView, clear_color_with_alpha);
		ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());

		// 更新平台窗口: 用于docking 多视口支持
		if (io.ConfigFlags & ImGuiConfigFlags_ViewportsEnable) {
			ImGui::UpdatePlatformWindows();
			ImGui::RenderPlatformWindowsDefault();
		}

		// 呈现
		HRESULT hr			= g_pSwapChain->Present(1, 0); // 使用垂直同步呈现
		// HRESULT hr = g_pSwapChain->Present(0, 0); // 不使用垂直同步呈现
		g_SwapChainOccluded = (hr == DXGI_STATUS_OCCLUDED);
	}

	// 清理
	ImGui_ImplDX11_Shutdown();
	ImGui_ImplWin32_Shutdown();
	ImGui::DestroyContext();

	CleanupDeviceD3D();
	DestroyWindow(hwnd);
	UnregisterClassW(wc.lpszClassName, wc.hInstance);

	return 0;
}
