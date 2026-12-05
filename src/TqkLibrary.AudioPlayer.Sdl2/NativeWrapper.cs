using System.Runtime.InteropServices;
using TqkLibrary.AudioPlayer.Sdl2.Enums;

namespace TqkLibrary.AudioPlayer.Sdl2
{
    internal static class NativeWrapper
    {
#if DEBUG
#if NETFRAMEWORK
        static NativeWrapper()
        {
            // Never throw here: an exception in a static ctor becomes a permanent
            // TypeInitializationException for the whole AppDomain. Use the AppDomain base
            // directory (GetEntryAssembly() is null under native hosts/test runners); if
            // SetDllDirectory fails the default DLL search order still applies.
            string path = Path.Combine(
                AppDomain.CurrentDomain.BaseDirectory,
                "runtimes",
                Environment.Is64BitProcess ? "win-x64" : "win-x86",
                "native"
                );
            if (Directory.Exists(path))
                SetDllDirectory(path);
        }

        [DllImport("Kernel32.dll", CharSet = CharSet.Unicode, CallingConvention = CallingConvention.Winapi)]
        internal static extern bool SetDllDirectory(string PathName);
#endif
#endif
        [DllImport("TqkLibrary.AudioPlayer.Sdl2.Native.dll", CharSet = CharSet.Unicode, CallingConvention = CallingConvention.Cdecl, SetLastError = true)]
        internal static extern IntPtr SdlDevice_Alloc(byte[]? deviceName, int freq, byte channels, ushort format);


        [DllImport("TqkLibrary.AudioPlayer.Sdl2.Native.dll", CharSet = CharSet.Unicode, CallingConvention = CallingConvention.Cdecl)]
        internal static extern void SdlDevice_Free(ref IntPtr ppSdlDevice);


        [DllImport("TqkLibrary.AudioPlayer.Sdl2.Native.dll", CharSet = CharSet.Unicode, CallingConvention = CallingConvention.Cdecl)]
        internal static extern SdlSourceQueueResult SdlDevice_QueueAudio(IntPtr pSdlDevice, byte[] data, uint len, float volume);


        [DllImport("TqkLibrary.AudioPlayer.Sdl2.Native.dll", CharSet = CharSet.Unicode, CallingConvention = CallingConvention.Cdecl)]
        internal static extern void SdlDevice_Pause(IntPtr pSdlDevice, int flag);


        [DllImport("TqkLibrary.AudioPlayer.Sdl2.Native.dll", CharSet = CharSet.Unicode, CallingConvention = CallingConvention.Cdecl)]
        internal static extern AudioStatus SdlDevice_GetStatus(IntPtr pSdlDevice);


        [DllImport("TqkLibrary.AudioPlayer.Sdl2.Native.dll", CharSet = CharSet.Unicode, CallingConvention = CallingConvention.Cdecl)]
        internal static extern uint SdlDevice_GetQueuedAudioSize(IntPtr pSdlDevice);


        [DllImport("TqkLibrary.AudioPlayer.Sdl2.Native.dll", CharSet = CharSet.Unicode, CallingConvention = CallingConvention.Cdecl)]
        internal static extern void SdlDevice_ClearQueuedAudio(IntPtr pSdlDevice);

        [DllImport("TqkLibrary.AudioPlayer.Sdl2.Native.dll", CharSet = CharSet.Unicode, CallingConvention = CallingConvention.Cdecl)]
        internal static extern int SdlDevice_GetNumAudioDevices();

        [DllImport("TqkLibrary.AudioPlayer.Sdl2.Native.dll", CharSet = CharSet.Unicode, CallingConvention = CallingConvention.Cdecl)]
        internal static extern IntPtr SdlDevice_GetAudioDeviceName(int index);
    }
}