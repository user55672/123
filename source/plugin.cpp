#include "plugin.h"

#include <RakNet/StringCompressor.h>

#include <sampapi/CChat.h>

using namespace std::placeholders;

namespace SAMP = sampapi::v037r1;

Plugin::Plugin(HMODULE handle) : handle(handle)
{
    hookGameLoop.set_dest(0x561B10);
    hookGameLoop.set_cb(std::bind(&Plugin::OnGameLoop, this, _1));
    hookGameLoop.install();

    hookWndProc.set_dest(0x747EB0);
    hookWndProc.set_cb(std::bind(&Plugin::OnWndProc, this, _1, _2, _3, _4, _5));
    hookWndProc.install();
}

Plugin::~Plugin()
{
    rakhook::destroy();

    StringCompressor::RemoveReference();
}

void Plugin::OnGameLoop(const decltype(hookGameLoop)& hook)
{
    static bool initialized = false;

    if (!initialized && SAMP::RefChat() && rakhook::initialize())
    {
        initialized = true;

        StringCompressor::AddReference();

        rakhook::on_receive_rpc += std::bind(&Plugin::OnReceiveRPC, this, _1, _2);
        rakhook::on_send_rpc += std::bind(&Plugin::OnSendRPC, this, _1, _2, _3, _4, _5, _6);
        rakhook::on_receive_packet += std::bind(&Plugin::OnReceivePacket, this, _1);
        rakhook::on_send_packet += std::bind(&Plugin::OnSendPacket, this, _1, _2, _3, _4);

        SAMP::RefChat()->AddMessage(-1, "plugin initialized");
    }

    return hook.call_trampoline();
}

LRESULT Plugin::OnWndProc(const decltype(hookWndProc)& hook, HWND windowHandle, UINT message, WPARAM data, LPARAM context)
{
    ImGui_ImplWin32_WndProcHandler(windowHandle, message, data, context);

    if (message == WM_KEYDOWN)
    {
        if (data == VK_F3 && (HIWORD(context) & KF_REPEAT) != KF_REPEAT)
        {
            render.ToggleMenu();
        }
    }

    return hook.call_trampoline(windowHandle, message, data, context);
}

bool Plugin::OnReceiveRPC(unsigned char& id, RakNet::BitStream* bitStream)
{
    return true;
}

bool Plugin::OnSendRPC(int& id, RakNet::BitStream* bitStream, PacketPriority& priority, PacketReliability& reliability, char& ordChannel, bool& shTimestamp)
{
    return true;
}

bool Plugin::OnReceivePacket(Packet* packet)
{
    return true;
}

bool Plugin::OnSendPacket(RakNet::BitStream* bitStream, PacketPriority& priority, PacketReliability& reliability, char& ordChannel)
{
    return true;
}