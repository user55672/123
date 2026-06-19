#pragma once

#include <kthook/kthook.hpp>

#include <imgui.h>

#include <d3d9.h>

class Render
{
public:
    Render();
    ~Render();

    void ToggleMenu();

private:
    bool isMenuActive = false;

    kthook::kthook_signal<HRESULT(__stdcall*)(IDirect3DDevice9*, const RECT*, const RECT*, HWND, const RGNDATA*)> hookPresent;
    kthook::kthook_signal<HRESULT(__stdcall*)(IDirect3DDevice9*, D3DPRESENT_PARAMETERS*)> hookReset;

    std::optional<HRESULT> OnPresent(const decltype(hookPresent)& hook, IDirect3DDevice9* device, const RECT* sourceRect, const RECT* destRect, HWND destWindowHandle, const RGNDATA* dirtyRegion);
    std::optional<HRESULT> OnLost(const decltype(hookReset)& hook, IDirect3DDevice9* device, D3DPRESENT_PARAMETERS* parameters);
    void OnReset(const decltype(hookReset)& hook, HRESULT& returnValue, IDirect3DDevice9* device, D3DPRESENT_PARAMETERS* parameters);

    void* GetFunctionAddress(int virtualTableIndex);

    void ShowCursor(bool state);
};

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND windowHandle, UINT message, WPARAM data, LPARAM context);