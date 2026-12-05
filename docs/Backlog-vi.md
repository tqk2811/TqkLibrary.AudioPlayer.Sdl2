# Backlog

### [Vừa] Không đưa ra thông điệp lỗi của SDL (`SDL_GetError`)

- **Vấn đề**: đã chuyển sang `SetLastError = true` + `Marshal.GetLastWin32Error()` và native đặt mã Win32 thật (`ERROR_OPEN_FAILED`, `ERROR_WRITE_FAULT`), nhưng chuỗi lỗi chi tiết của SDL (`SDL_GetError()`) vẫn bị bỏ; muốn đưa ra phải thêm export native + API công khai (vd đưa vào message exception).
- **Vị trí**: `src/TqkLibrary.AudioPlayer.Sdl2/SdlDevice.cs:40`, `src/TqkLibrary.AudioPlayer.Sdl2.Native/SdlDevice.cpp:66`
- **Vì sao**: exception chỉ có mã Win32 chung chung, khó chẩn đoán lỗi mở thiết bị.
- **Ngày ghi**: 2026-11-30 (cập nhật 2026-12-06)

### [Vừa] Static ctor `SetDllDirectory` chỉ có ở build DEBUG

- **Vấn đề**: khối nạp `runtimes\win-*\native` cho .NET Framework bọc trong `#if DEBUG`; dùng `Assembly.GetEntryAssembly()` (null khi host native/test runner) rồi ném exception trong static ctor.
- **Vị trí**: `src/TqkLibrary.AudioPlayer.Sdl2/NativeWrapper.cs:9-29`
- **Vì sao**: Debug/Release tìm DLL khác nhau; ném trong static ctor thành `TypeInitializationException` vĩnh viễn cho cả AppDomain.
- **Ngày ghi**: 2026-11-30

### [Thấp] Build C# lỗi GitVersion trên nhánh phụ (`No base versions determined`)

- **Vấn đề**: `GitVersion.yml` chỉ khai nhánh `master`/`main`; build `TqkLibrary.AudioPlayer.Sdl2.csproj` trên nhánh khác (vd `fix/...`) thì task GitVersion.MsBuild ném `No base versions determined on the current branch`, phải thêm `-p:DisableGitVersionTask=true`.
- **Vị trí**: `GitVersion.yml:1-9`
- **Vì sao**: không build được nhánh tính năng/worktree nếu không tắt GitVersion.
- **Ngày ghi**: 2026-12-06
