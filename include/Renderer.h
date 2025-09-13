#ifndef RENDERER_H
#define RENDERER_H
#include <Windows.h>
#include <d3d11.h>

// 全局变量声明
extern ID3D11Device *g_pd3dDevice;
extern ID3D11DeviceContext *g_pd3dDeviceContext;
extern IDXGISwapChain *g_pSwapChain;
extern bool g_SwapChainOccluded;
extern unsigned int g_ResizeWidth, g_ResizeHeight;
extern ID3D11RenderTargetView *g_mainRenderTargetView;

// 函数声明
bool CreateDeviceD3D(HWND hWnd);
void CleanupDeviceD3D();
void CreateRenderTarget();
void CleanupRenderTarget();

#endif // RENDERER_H