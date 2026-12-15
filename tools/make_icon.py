# SPDX-License-Identifier: GPL-3.0-or-later
# CCNerdScreenSaver - Copyright (c) 2026 Markus Debus, CITRO Computer
# Generates src/CCNerdScreenSaver.ico: a terminal window wearing nerd glasses.
import os
from PIL import Image, ImageDraw, ImageFont

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, "..", "src", "CCNerdScreenSaver.ico")
FONT = "/usr/share/fonts/truetype/dejavu/DejaVuSansMono-Bold.ttf"

S = 1024  # draw large, scale down
img = Image.new("RGBA", (S, S), (0, 0, 0, 0))
d = ImageDraw.Draw(img)
green = (51, 255, 102, 255)
dark = (8, 20, 10, 255)

# terminal window
d.rounded_rectangle((40, 80, S - 40, S - 60), radius=110, fill=dark, outline=green, width=40)
d.rectangle((80, 120, S - 80, 230), fill=(20, 60, 30, 255))
for i, c in enumerate([(255, 95, 86), (255, 189, 46), (39, 201, 63)]):
    cx = 160 + i * 110
    d.ellipse((cx - 32, 175 - 32, cx + 32, 175 + 32), fill=c + (255,))

# nerd glasses
white = (240, 255, 240, 255)
w = 46
d.rounded_rectangle((170, 300, 470, 520), radius=60, outline=white, width=w)
d.rounded_rectangle((554, 300, 854, 520), radius=60, outline=white, width=w)
d.line((470, 380, 554, 380), fill=white, width=w)
d.line((170, 360, 95, 320), fill=white, width=w)
d.line((854, 360, 929, 320), fill=white, width=w)

# prompt
font = ImageFont.truetype(FONT, 300)
d.text((140, 560), ">_", font=font, fill=green)

sizes = [16, 24, 32, 48, 64, 128, 256]
imgs = [img.resize((z, z), Image.LANCZOS) for z in sizes]
imgs[-1].save(OUT, format="ICO", sizes=[(z, z) for z in sizes], append_images=imgs[:-1])
imgs[-1].save("/tmp/icon_preview.png")
print("written", OUT)
