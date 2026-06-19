#include "plugin.h"

#include <memory>

std::unique_ptr<Plugin> plugin;

BOOL APIENTRY DllMain(HMODULE handle, DWORD reason, LPVOID reserved)
{
    switch (reason)
    {
        case DLL_PROCESS_ATTACH:
        {
            DisableThreadLibraryCalls(handle);

            plugin = std::make_unique<Plugin>(handle);

            break;
        }

        case DLL_PROCESS_DETACH:
        {
            plugin.reset();

            break;
        }
    }

    return TRUE;
}