#include "render.h"

#include <imgui_impl_dx9.h>
#include <imgui_impl_win32.h>

using namespace std::placeholders;

Render::Render()
{
    hookPresent.set_dest(GetFunctionAddress(17));
    hookPresent.before.connect(std::bind(&Render::OnPresent, this, _1, _2, _3, _4, _5, _6));
    hookPresent.install();

    hookReset.set_dest(GetFunctionAddress(16));
    hookReset.before.connect(std::bind(&Render::OnLost, this, _1, _2, _3));
    hookReset.after.connect(std::bind(&Render::OnReset, this, _1, _2, _3, _4));
    hookReset.install();
}

Render::~Render()
{
    if (isMenuActive)
    {
        ToggleMenu();
    }

    if (ImGui::GetCurrentContext())
    {
        ImGui_ImplDX9_Shutdown();
        ImGui_ImplWin32_Shutdown();
        ImGui::DestroyContext();
    }
}

void Render::ToggleMenu()
{
    isMenuActive = !isMenuActive;

    ShowCursor(isMenuActive);

    ImGui::GetIO().MouseDrawCursor = isMenuActive;
}

std::optional<HRESULT> Render::OnPresent(const decltype(hookPresent)& hook, IDirect3DDevice9* device, const RECT* sourceRect, const RECT* destRect, HWND destWindowHandle, const RGNDATA* dirtyRegion)
{
    static bool initialized = false;

    if (!initialized)
    {
        initialized = true;

        ImGui::CreateContext();

        ImGuiIO& io = ImGui::GetIO();

        io.ConfigFlags |= ImGuiConfigFlags_NoMouseCursorChange;
        io.IniFilename = nullptr;

        ImGui_ImplWin32_Init(**reinterpret_cast<HWND**>(0xC17054));
        ImGui_ImplDX9_Init(device);
    }

    if (isMenuActive)
    {
        ImGui_ImplDX9_NewFrame();
        ImGui_ImplWin32_NewFrame();
        ImGui::NewFrame();

        ImGui::SetNextWindowPos(ImVec2(100.0f, 100.0f), ImGuiCond_FirstUseEver);
        ImGui::SetNextWindowSize(ImVec2(300.0f, 300.0f), ImGuiCond_FirstUseEver);

        ImGui::Begin("samp plugin", nullptr);
        {
            ImGui::Text("sample text");
        }
        ImGui::End();

        ImGui::EndFrame();
        ImGui::Render();
        ImGui_ImplDX9_RenderDrawData(ImGui::GetDrawData());
    }

    return std::nullopt;
}

std::optional<HRESULT> Render::OnLost(const decltype(hookReset)& hook, IDirect3DDevice9* device, D3DPRESENT_PARAMETERS* parameters)
{
    ImGui_ImplDX9_InvalidateDeviceObjects();

    return std::nullopt;
}

void Render::OnReset(const decltype(hookReset)& hook, HRESULT& returnValue, IDirect3DDevice9* device, D3DPRESENT_PARAMETERS* parameters)
{
    ImGui_ImplDX9_CreateDeviceObjects();
}

void* Render::GetFunctionAddress(int virtualTableIndex)
{
    static std::uintptr_t device = [](std::size_t length)
    {
        std::string path(MAX_PATH, '\0');

        if (auto size = GetSystemDirectoryA(path.data(), MAX_PATH))
        {
            path.resize(size);

            path += "\\d3d9.dll";

            std::uintptr_t objectBase = reinterpret_cast<std::uintptr_t>(LoadLibraryA(path.c_str()));

            while (objectBase++ < objectBase + length)
            {
                if (*reinterpret_cast<std::uint16_t*>(objectBase + 0x00) == 0x06C7 && *reinterpret_cast<std::uint16_t*>(objectBase + 0x06) == 0x8689 && *reinterpret_cast<std::uint16_t*>(objectBase + 0x0C) == 0x8689)
                {
                    objectBase += 2;

                    break;
                }
            }

            return objectBase;
        }

        return std::uintptr_t(0);
    }(0x128000);

    return (*reinterpret_cast<void***>(device))[virtualTableIndex];
}

void Render::ShowCursor(bool state)
{
    static unsigned long updateMouseProtection, mouseSetPositionProtectionFirst, mouseSetPositionProtectionSecond;

    if (state)
    {
        VirtualProtect(reinterpret_cast<void*>(0x53F3C6U), 5U, PAGE_EXECUTE_READWRITE, &updateMouseProtection);
        VirtualProtect(reinterpret_cast<void*>(0x53E9F1U), 5U, PAGE_EXECUTE_READWRITE, &mouseSetPositionProtectionFirst);
        VirtualProtect(reinterpret_cast<void*>(0x748A1BU), 5U, PAGE_EXECUTE_READWRITE, &mouseSetPositionProtectionSecond);

        *reinterpret_cast<unsigned char*>(0x53F3C6U) = 0xE9U;
        *reinterpret_cast<unsigned int*>(0x53F3C6U + 1U) = 0x15BU;

        memset(reinterpret_cast<void*>(0x53E9F1U), 0x90, 5U);
        memset(reinterpret_cast<void*>(0x748A1BU), 0x90, 5U);
    }
    else
    {
        memcpy(reinterpret_cast<void*>(0x53F3C6U), "\xE8\x95\x6C\x20\x00", 5U);
        memcpy(reinterpret_cast<void*>(0x53E9F1U), "\xE8\xAA\xAA\x0D\x00", 5U);
        memcpy(reinterpret_cast<void*>(0x748A1BU), "\xE8\x80\x0A\xED\xFF", 5U);

        reinterpret_cast<void(__cdecl*)()>(0x541BD0U)();
        reinterpret_cast<void(__cdecl*)()>(0x541DD0U)();

        VirtualProtect(reinterpret_cast<void*>(0x53F3C6U), 5U, updateMouseProtection, &updateMouseProtection);
        VirtualProtect(reinterpret_cast<void*>(0x53E9F1U), 5U, mouseSetPositionProtectionFirst, &mouseSetPositionProtectionFirst);
        VirtualProtect(reinterpret_cast<void*>(0x748A1BU), 5U, mouseSetPositionProtectionSecond, &mouseSetPositionProtectionSecond);
    }
}