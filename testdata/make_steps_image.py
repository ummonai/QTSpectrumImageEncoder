import sys
from pathlib import Path

from PIL import Image, ImageDraw

WIDTH = 1024
HEIGHT = 512
STEPS = 8
MARGIN = 16

out_dir = Path(sys.argv[1]) if len(sys.argv) > 1 else Path(__file__).resolve().parent
out_dir.mkdir(parents=True, exist_ok=True)

linear_levels = [round(255 * (STEPS - i) / STEPS) for i in range(STEPS)]
log_levels = [round(255 / 2 ** i) for i in range(STEPS)]

image = Image.new("L", (WIDTH, HEIGHT), 0)
draw = ImageDraw.Draw(image)
cell_width = WIDTH / STEPS
row_height = HEIGHT / 2

for row, levels in enumerate((linear_levels, log_levels)):
    top = row * row_height
    for i, level in enumerate(levels):
        left = i * cell_width
        draw.rectangle(
            (round(left + MARGIN), round(top + MARGIN), round(left + cell_width - MARGIN) - 1, round(top + row_height - MARGIN) - 1),
            fill=level,
        )

path = out_dir / "steps_test.png"
image.save(path)
print(path)
print("top (linear):   ", linear_levels)
print("bottom (log, -6 dB per step):", log_levels)
