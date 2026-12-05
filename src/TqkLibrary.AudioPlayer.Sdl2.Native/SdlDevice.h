#ifndef _H_SdlDevice_H_
#define _H_SdlDevice_H_
enum SdlSourceQueueResult : INT32
{
	SdlSourceQueue_Failed = -1,
	SdlSourceQueue_Success = 0,
	SdlSourceQueue_QueueFailed = 1,
};

// Ref-counted lazy init of the SDL audio subsystem (thread-safe).
// Acquire returns FALSE (and sets Win32 last error) when SDL cannot be initialized.
// The last Release shuts SDL down (SDL_QuitSubSystem + SDL_Quit).
BOOL SdlAudio_Acquire();
VOID SdlAudio_Release();

class SdlDevice
{
public:
	SdlDevice();
	~SdlDevice();

	BOOL Init(const char* deviceName, int freq, Uint8 channels, SDL_AudioFormat format);

	SdlSourceQueueResult QueueAudio(const Uint8* data, Uint32 len, FLOAT volume);
	VOID Pause(INT32 flag);
	SDL_AudioStatus GetStatus();
	UINT32 GetQueuedAudioSize();
	VOID ClearQueuedAudio();

private:
	SDL_AudioDeviceID _deviceId{ 0 };
	SDL_AudioFormat _format{ 0 };
	BOOL _sdlAcquired{ FALSE };
};
#endif
