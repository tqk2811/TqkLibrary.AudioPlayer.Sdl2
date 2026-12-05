#include "pch.h"
#include "Exports.h"
#include <string>
SdlDevice* SdlDevice_Alloc(const char* deviceName, int freq, Uint8 channels, SDL_AudioFormat format)
{
	SetLastError(0);
	SdlDevice* pdevice = new SdlDevice();
	if (pdevice->Init(deviceName, freq, channels, format))
	{
		return pdevice;
	}
	else
	{
		delete pdevice;
		return nullptr;
	}
}
void SdlDevice_Free(SdlDevice** ppSdlDevice)
{
	if (ppSdlDevice)
	{
		SdlDevice* pdevice = *ppSdlDevice;
		if (pdevice)
		{
			delete pdevice;
			*ppSdlDevice = nullptr;
		}
	}
}
SdlSourceQueueResult SdlDevice_QueueAudio(SdlDevice* pSdlDevice, const Uint8* data, Uint32 len, FLOAT volume)
{
	SetLastError(0);
	if (!pSdlDevice)
		return SdlSourceQueueResult::SdlSourceQueue_Failed;
	return pSdlDevice->QueueAudio(data, len, volume);
}

VOID SdlDevice_Pause(SdlDevice* pSdlDevice, INT32 flag)
{
	SetLastError(0);
	if (pSdlDevice)
	{
		pSdlDevice->Pause(flag);
	}
}
SDL_AudioStatus SdlDevice_GetStatus(SdlDevice* pSdlDevice)
{
	SetLastError(0);
	if (pSdlDevice)
	{
		return pSdlDevice->GetStatus();
	}
	return (SDL_AudioStatus)-1;
}
UINT32 SdlDevice_GetQueuedAudioSize(SdlDevice* pSdlDevice)
{
	SetLastError(0);
	if (pSdlDevice)
	{
		return pSdlDevice->GetQueuedAudioSize();
	}
	return 0;
}
VOID SdlDevice_ClearQueuedAudio(SdlDevice* pSdlDevice)
{
	SetLastError(0);
	if (pSdlDevice)
	{
		pSdlDevice->ClearQueuedAudio();
	}
}
int SdlDevice_GetNumAudioDevices()
{
	SetLastError(0);
	if (!SdlAudio_Acquire())
		return -1;
	int count = SDL_GetNumAudioDevices(0);
	SdlAudio_Release();
	return count;
}
const char* SdlDevice_GetAudioDeviceName(int index)
{
	SetLastError(0);
	// SDL's string is only valid while the audio subsystem stays initialized,
	// so copy it before releasing our reference.
	static thread_local std::string s_name;
	if (!SdlAudio_Acquire())
		return nullptr;
	const char* name = SDL_GetAudioDeviceName(index, 0);
	BOOL found = name != nullptr;
	if (found)
		s_name = name;
	SdlAudio_Release();
	return found ? s_name.c_str() : nullptr;
}