#pragma once

#include "render.h"

#include <RakHook/rakhook.hpp>

class Plugin
{
public:
    Plugin(HMODULE handle);
    ~Plugin();

private:
    HMODULE handle;

    Render render;

    kthook::kthook_simple<void(__cdecl*)()> hookGameLoop;
    kthook::kthook_simple<LRESULT(__stdcall*)(HWND, UINT, WPARAM, LPARAM)> hookWndProc;

    void OnGameLoop(const decltype(hookGameLoop)& hook);
    LRESULT OnWndProc(const decltype(hookWndProc)& hook, HWND windowHandle, UINT message, WPARAM data, LPARAM context);
    
    bool OnReceiveRPC(unsigned char& id, RakNet::BitStream* bitStream);
    bool OnSendRPC(int& id, RakNet::BitStream* bitStream, PacketPriority& priority, PacketReliability& reliability, char& ordChannel, bool& shTimestamp);
    bool OnReceivePacket(Packet* packet);
    bool OnSendPacket(RakNet::BitStream* bitStream, PacketPriority& priority, PacketReliability& reliability, char& ordChannel);
};