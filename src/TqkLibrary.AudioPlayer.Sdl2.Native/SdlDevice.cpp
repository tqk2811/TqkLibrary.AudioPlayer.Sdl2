#include "pch.h"
#include "SdlDevice.h"
#include <mutex>

static std::mutex g_sdlAudioMutex;
static int g_sdlAudioRefCount = 0;

BOOL SdlAudio_Acquire()
{
	std::lock_guard<std::mutex> lock(g_sdlAudioMutex);
	if (g_sdlAudioRefCount == 0)
	{
		if (SDL_InitSubSystem(SDL_INIT_AUDIO) != 0)
		{
			SetLastError(ERROR_DLL_INIT_FAILED);
			return FALSE;
		}
	}
	g_sdlAudioRefCount++;
	return TRUE;
}
VOID SdlAudio_Release()
{
	std::lock_guard<std::mutex> lock(g_sdlAudioMutex);
	if (g_sdlAudioRefCount <= 0)
		return;
	if (--g_sdlAudioRefCount == 0)
	{
		// Only release the audio subsystem we initialized: SDL_Quit would also shut down
		// video/joystick/etc. that other code in the same process may be using.
		SDL_QuitSubSystem(SDL_INIT_AUDIO);
	}
}

SdlDevice::SdlDevice() {

}
SdlDevice::~SdlDevice() {
	if (this->_deviceId != 0)
		SDL_CloseAudioDevice(this->_deviceId);
	this->_deviceId = 0;
	if (this->_sdlAcquired)
	{
		SdlAudio_Release();
		this->_sdlAcquired = FALSE;
	}
}

BOOL SdlDevice::Init(const char* deviceName, int freq, Uint8 channels, SDL_AudioFormat format) {
	if (!this->_sdlAcquired)
	{
		if (!SdlAudio_Acquire())
			return FALSE;
		this->_sdlAcquired = TRUE;
	}
	SDL_AudioSpec want, have;
	SDL_zero(want);
	SDL_zero(have);
	want.freq = freq;
	want.channels = channels;
	want.format = format;
	this->_format = format;
	this->_deviceId = SDL_OpenAudioDevice(deviceName, 0, &want, &have, 0);
	if (this->_deviceId == 0)
	{
		SetLastError(ERROR_OPEN_FAILED);
		return FALSE;
	}
	SDL_PauseAudioDevice(this->_deviceId, 0);
	return TRUE;
}

SdlSourceQueueResult SdlDevice::QueueAudio(const Uint8* data, Uint32 len, FLOAT volume) {
	if (this->_deviceId == 0)
		return SdlSourceQueueResult::SdlSourceQueue_Failed;

	if (volume != 1.0f) {
		Uint8* mixed = (Uint8*)SDL_malloc(len);
		if (mixed) {
			SDL_memset(mixed, this->_format == AUDIO_U8 ? 128 : 0, len);
			int sdl_volume = (int)(volume * SDL_MIX_MAXVOLUME);
			if (sdl_volume < 0) sdl_volume = 0;
			if (sdl_volume > SDL_MIX_MAXVOLUME) sdl_volume = SDL_MIX_MAXVOLUME;

			SDL_MixAudioFormat(mixed, data, this->_format, len, sdl_volume);
			int queueResult = SDL_QueueAudio(this->_deviceId, mixed, len);
			SDL_free(mixed);

			if (queueResult != 0) {
				// SDL returns -1 here, not a Win32 code; report a real Win32 error instead.
				SetLastError(ERROR_WRITE_FAULT);
#if _DEBUG
				auto msg = SDL_GetError();
#endif
				return SdlSourceQueueResult::SdlSourceQueue_QueueFailed;
			}
			return SdlSourceQueueResult::SdlSourceQueue_Success;
		}
	}

	int queueResult = SDL_QueueAudio(this->_deviceId, data, len);
	if (queueResult != 0)
	{
		// SDL returns -1 here, not a Win32 code; report a real Win32 error instead.
		SetLastError(ERROR_WRITE_FAULT);

#if _DEBUG
		auto msg = SDL_GetError();
#endif

		return SdlSourceQueueResult::SdlSourceQueue_QueueFailed;
	}
	return SdlSourceQueueResult::SdlSourceQueue_Success;
}


VOID SdlDevice::Pause(INT32 flag)
{
	SDL_PauseAudioDevice(this->_deviceId, flag);
}

SDL_AudioStatus SdlDevice::GetStatus()
{
	return SDL_GetAudioDeviceStatus(this->_deviceId);
}

UINT32 SdlDevice::GetQueuedAudioSize() 
{
	return SDL_GetQueuedAudioSize(this->_deviceId);
}

VOID SdlDevice::ClearQueuedAudio()
{
	SDL_ClearQueuedAudio(this->_deviceId);
}