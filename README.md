# QTSpectrumImageEncoder

![QTSpectrumImageEncoder screenshot](img/screenshot.png)

App for encoding an image into the spectrogram of an audio file using Qt 6 for GUI.

## Features

### Basic drawing

Draw directly on the canvas with the mouse. The canvas maps to the spectrum: the
horizontal axis is time, the vertical axis is frequency (low at the bottom).

- **Drawing -> Pen size** – pen width in pixels
- **Drawing -> Intensity** – pen brightness
- **Drawing -> Clear** – erases the drawing

### Image import with simple processing

**Image -> Load...** places a PNG, JPG or BMP image under the drawing. The image
is converted to grayscale and can be adjusted:

- **Image -> X / Y** – position of the bottom-left corner, in percent of the
  spectrum length and frequency range
- **Image -> Scale** – size in percent of the original image
- **Image -> Fit vertically / Fit horizontally** – fit the image to the full
  frequency range or the full length (both together stretch it to the whole
  spectrum); **Image -> Scale** then shows the resulting value
- **Image -> Exposure** – brightness in stops (+1 EV doubles, −1 EV halves)
- **Image -> Invert** – inverts brightness; transparent areas stay silent
- **Image -> Remove** – removes the image

### Logarithmic (dB) mapping

Pixel brightness is mapped to a level in decibels instead of a linear amplitude
(**Conversion -> Log mapping**, default range 80 dB). The darkest non-black pixel
sits at the bottom of the range and white at 0 dB.

Spectrograms are displayed on a dB scale, so with linear amplitude mapping the
whole grayscale range was squeezed into the top part of the display (50 % gray is
only −6 dB) and the spectrum looked "burnt out": mid-tones appeared almost white
and details were visible only after lowering the exposure a lot. With dB mapping
gray levels of the image correspond to brightness levels of the spectrogram.

### Randomized phase

Each image row is a sine with its own frequency. Rows are evenly spaced in
frequency, so when all sines start with the same phase they add up to a train of
clicks repeating every 1 / (frequency step) seconds. This shows up as vertical
stripes in the spectrogram and creates high peaks that make normalization turn
the rest of the signal down.

**Conversion -> Random phase** gives every row a random starting phase (with a
fixed seed, so the result is repeatable), which removes the stripes and lowers
the crest factor.

### Playback

**Play** plays the converted audio (Qt Multimedia `QAudioSink`, samples are
streamed directly from memory). There is no custom audio callback: the whole
sample buffer is handed to the sink, which reads it as needed. A red line shows
the current position on the spectrogram and the waveform, updated every 16 ms
(~60 fps).

## Limitations

The drawing/image canvas size scales with the window, but before conversion it is
resampled to the encoder input size. The height is set to a constant 512 pixels
(TODO) and the width is calculated from **Conversion -> Output length** ×
**Conversion -> Pixels per second** (e.g. 10 s × 256 = 2560 pixels).

As a result:

- An imported image is resampled twice (original -> canvas -> encoder input), so
  details are lost when the canvas is smaller than the encoder input (the canvas
  is usually lower than 512 pixels).
- The drawing is stored in canvas pixels and does not scale with the window, so
  its position in time and frequency depends on the window size at the moment of
  conversion.

## Environment setup (common)

### Python (test data)

The scripts in `testdata/` generate test images and WAV files. They are not
needed to build the application. Requirements:

- Python 3
- Pillow (`PIL`)
- NumPy

Installation:

- Windows: `py -m pip install pillow numpy`
- Linux Ubuntu: `sudo apt install -y python3-pil python3-numpy`

Run from the `testdata/` folder: `run.bat` on Windows (uses the `py` launcher),
`run.sh` on Linux. `run.sh` calls `python`, which on Ubuntu requires the
`python-is-python3` package (or run the scripts with `python3`).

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

- `File -> Open -> Folder…` -> select the repository folder and choose the
  `Visual Studio 2026 x64` preset, or
- after step 3, open `build\vs2026-x64\QTSpectrumImageEncoder.slnx`.

### Notes

- The vcpkg version is pinned by `builtin-baseline` in `vcpkg.json`. To update Qt:
  `git -C $env:VCPKG_ROOT pull`, then `vcpkg x-update-baseline`.
- Qt modules are selected in `vcpkg.json` -> `qtbase.features`.

## Environment setup (Linux Ubuntu: gcc+distro packages)

On Linux the project uses Qt from the distribution packages instead of vcpkg
(building Qt from source is slow and needs a lot of RAM). Tested on
Ubuntu 26.04 LTS with Qt 6.10.2, GCC and CMake 4.2.

### Requirements

- GCC with C++20 support (`build-essential`)
- CMake ≥ 3.25 and Ninja
- Qt 6 development packages: Base (Core, Gui, Widgets) and Multimedia

### Steps

1. Install the dependencies (Ubuntu/Debian):

   ```bash
   sudo apt install -y build-essential cmake ninja-build qt6-base-dev qt6-multimedia-dev
   ```

2. Configure the project:

   ```bash
   cmake --preset linux-ninja
   ```

3. Build:

   ```bash
   cmake --build --preset linux-debug    # or linux-release
   ```

   Output: `build/linux-ninja/Debug/QTSpectrumImageEncoder`

4. Run:

   ```bash
   ./build/linux-ninja/Debug/QTSpectrumImageEncoder
   ```

### Notes

- The `linux-ninja` preset is visible only on Linux; the `vs2026-x64` preset
  and its `debug`/`release` build presets are for Windows.
- JPEG support and audio playback (FFmpeg backend of Qt Multimedia) come with the
  packages above; nothing is copied next to the executable.
