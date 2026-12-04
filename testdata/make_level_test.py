import sys
import wave
from pathlib import Path

import numpy as np

FS = 44100
FREQ = 5000.0
STEP_DB = 6
MIN_DB = -120
TONE_S = 1.0
GAP_S = 0.25
RAMP_S = 12.0
FADE_S = 0.005

out_dir = Path(sys.argv[1]) if len(sys.argv) > 1 else Path(__file__).resolve().parent
out_dir.mkdir(parents=True, exist_ok=True)

def fade(n):
    f = np.ones(n)
    k = int(FADE_S * FS)
    ramp = 0.5 - 0.5 * np.cos(np.linspace(0, np.pi, k))
    f[:k] = ramp
    f[-k:] = ramp[::-1]
    return f

parts = []
legend = ["start_s;end_s;level_dbfs;description"]
t0 = 0.0
gap = np.zeros(int(GAP_S * FS))
phase = 0.0

def tone(n, amplitude):
    global phase
    idx = np.arange(n)
    s = amplitude * np.sin(phase + 2 * np.pi * FREQ * idx / FS)
    phase += 2 * np.pi * FREQ * n / FS
    return s

parts.append(gap); t0 += GAP_S
for level in range(0, MIN_DB - 1, -STEP_DB):
    n = int(TONE_S * FS)
    parts.append(tone(n, 10 ** (level / 20)) * fade(n))
    legend.append(f"{t0:.2f};{t0 + TONE_S:.2f};{level};step")
    t0 += TONE_S
    parts.append(gap); t0 += GAP_S

n = int(RAMP_S * FS)
levels = np.linspace(0, MIN_DB, n)
parts.append(tone(n, 1.0) * 10 ** (levels / 20) * fade(n))
legend.append(f"{t0:.2f};{t0 + RAMP_S:.2f};0..{MIN_DB};continuous ramp, linear in dB")
t0 += RAMP_S
parts.append(gap); t0 += GAP_S

signal = np.concatenate(parts)
peak = 2 ** 23 - 1
pcm = np.clip(np.round(signal * peak), -peak - 1, peak).astype(np.int32)
raw = pcm.astype('<i4').tobytes()
raw24 = b"".join(raw[i:i + 3] for i in range(0, len(raw), 4))

wav_path = out_dir / "level_test_44k1_5kHz_0_to_-120dB.wav"
with wave.open(str(wav_path), "wb") as w:
    w.setnchannels(1)
    w.setsampwidth(3)
    w.setframerate(FS)
    w.writeframes(raw24)

(out_dir / "level_test_legend.csv").write_text("\n".join(legend) + "\n", encoding="utf-8")
print(wav_path, f"{len(signal) / FS:.2f} s")
