# QTSpectrumImageEncoder

App for encoding an image into the spectrogram of an audio file using Qt 6 for GUI.

## Environment setup (Windows: VS+vcpkg)

### Requirements

- Visual Studio 2026 with the **Desktop development with C++** workload
- CMake ≥ 3.25 (the one bundled with VS works too)
- Git

### Steps

1. Install vcpkg (once):

   ```powershell
   git clone https://github.com/microsoft/vcpkg C:\devel\vcpkg
   C:\devel\vcpkg\bootstrap-vcpkg.bat -disableMetrics
   ```

2. Set the `VCPKG_ROOT` variable (once, then restart the terminal / VS):

   ```powershell
   [Environment]::SetEnvironmentVariable('VCPKG_ROOT', 'C:\devel\vcpkg', 'User')
   ```

3. Configure the project. vcpkg reads `vcpkg.json` and builds Qt automatically
   (the first run takes several minutes; later runs use the binary cache):

   ```powershell
   cmake --preset vs2026-x64
   ```

4. Build:

   ```powershell
   cmake --build --preset debug
   ```

   Output: `build\vs2026-x64\Debug\QTSpectrumImageEncoder.exe` (the Qt DLLs are
   copied next to the exe by vcpkg).

### Working in Visual Studio

- `File → Open → Folder…` → select the repository folder and choose the
  `Visual Studio 2026 x64` preset, or
- after step 3, open `build\vs2026-x64\QTSpectrumImageEncoder.slnx`.

### Notes

- The vcpkg version is pinned by `builtin-baseline` in `vcpkg.json`. To update Qt:
  `git -C $env:VCPKG_ROOT pull`, then `vcpkg x-update-baseline`.
- Qt modules are selected in `vcpkg.json` → `qtbase.features`.

## Environment setup (Linux)

TODO
