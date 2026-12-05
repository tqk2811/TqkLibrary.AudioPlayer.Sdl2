// dllmain.cpp : Defines the entry point for the DLL application.
#include "pch.h"

BOOL APIENTRY DllMain( HMODULE hModule,
                       DWORD  ul_reason_for_call,
                       LPVOID lpReserved
                     )
{
    switch (ul_reason_for_call)
    {
    // SDL is not initialized here: starting the audio backend (threads, COM/WASAPI)
    // under the loader lock can deadlock. It is initialized lazily and ref-counted
    // per user (see SdlAudio_Acquire / SdlAudio_Release in SdlDevice.cpp).
    case DLL_PROCESS_ATTACH:
    case DLL_THREAD_ATTACH:
    case DLL_THREAD_DETACH:
    case DLL_PROCESS_DETACH:
        break;
    }
    return TRUE;
}

