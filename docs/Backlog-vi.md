# Backlog

### [Vừa] Lấy mã lỗi bằng P/Invoke trực tiếp `Kernel32.GetLastError`

- **Vấn đề**: `NativeWrapper.GetLastError()` gọi thẳng `GetLastError` thay vì khai `SetLastError = true` trên hàm native rồi dùng `Marshal.GetLastWin32Error()`; runtime có thể ghi đè last-error giữa hai lần gọi. Native còn `SetLastError(queueResult)` (giá trị -1 của SDL, không phải mã Win32) và không đưa ra `SDL_GetError()`.
- **Vị trí**: `src/TqkLibrary.AudioPlayer.Sdl2/NativeWrapper.cs:30-31`, `src/TqkLibrary.AudioPlayer.Sdl2/SdlDevice.cs:33`, `src/TqkLibrary.AudioPlayer.Sdl2.Native/SdlDevice.cpp:43,56`
- **Vì sao**: "last error" trong exception không đáng tin, mất thông tin lỗi thật của SDL.
- **Ngày ghi**: 2026-11-30

### [Vừa] Static ctor `SetDllDirectory` chỉ có ở build DEBUG

- **Vấn đề**: khối nạp `runtimes\win-*\native` cho .NET Framework bọc trong `#if DEBUG`; dùng `Assembly.GetEntryAssembly()` (null khi host native/test runner) rồi ném exception trong static ctor.
- **Vị trí**: `src/TqkLibrary.AudioPlayer.Sdl2/NativeWrapper.cs:9-29`
- **Vì sao**: Debug/Release tìm DLL khác nhau; ném trong static ctor thành `TypeInitializationException` vĩnh viễn cho cả AppDomain.
- **Ngày ghi**: 2026-11-30

### [Thấp] Chữ ký `SdlDevice_Pause` sai, không chặn dùng sau Dispose

- **Vấn đề**: P/Invoke `SdlDevice_Pause` khai trả `SdlSourceQueueResult` trong khi native trả `VOID`. Các hàm `QueueAudio`/`Pause`/`GetStatus` sau `Dispose` truyền `IntPtr.Zero` và trả giá trị giả (`Failed`, 0) thay vì `ObjectDisposedException`.
- **Vị trí**: `src/TqkLibrary.AudioPlayer.Sdl2/NativeWrapper.cs:46-47`, `src/TqkLibrary.AudioPlayer.Sdl2/SdlDevice.cs:50-78`
- **Vì sao**: chữ ký sai đọc giá trị rác thanh ghi; lỗi vòng đời bị che.
- **Ngày ghi**: 2026-11-30

### [Thấp] `WaitUntilPlayCompleteAsync(TimeSpan)` ép `TotalMilliseconds` sang `int`

- **Vấn đề**: `(int)waitTime.TotalMilliseconds` tràn với khoảng thời gian lớn (> ~24,8 ngày); giá trị âm khác -1 ném `ArgumentOutOfRangeException`.
- **Vị trí**: `src/TqkLibrary.AudioPlayer.Sdl2/SdlDevice.cs:111`
- **Vì sao**: nên dùng overload `CancellationTokenSource(TimeSpan)`.
- **Ngày ghi**: 2026-11-30

### [Thấp] Build C# lỗi GitVersion trên nhánh phụ (`No base versions determined`)

- **Vấn đề**: `GitVersion.yml` chỉ khai nhánh `master`/`main`; build `TqkLibrary.AudioPlayer.Sdl2.csproj` trên nhánh khác (vd `fix/...`) thì task GitVersion.MsBuild ném `No base versions determined on the current branch`, phải thêm `-p:DisableGitVersionTask=true`.
- **Vị trí**: `GitVersion.yml:1-9`
- **Vì sao**: không build được nhánh tính năng/worktree nếu không tắt GitVersion.
- **Ngày ghi**: 2026-12-06
