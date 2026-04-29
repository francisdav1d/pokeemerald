"""
Convert the rendered Littleroot Town PNG into a compact binary file
that the C++ engine can load at runtime.
Format: [width:u16][height:u16][pixels: width*height*3 bytes of RGB]
"""
from PIL import Image
import struct

img = Image.open("game/data/littleroot_town.png").convert("RGB")
# Scale 2x for our 32-pixel tile engine
img2x = img.resize((img.width * 2, img.height * 2), Image.NEAREST)

w, h = img2x.size
print(f"Map image: {w}x{h}")

with open("game/data/littleroot.bin", "wb") as f:
    f.write(struct.pack("<HH", w, h))
    for y in range(h):
        for x in range(w):
            r, g, b = img2x.getpixel((x, y))
            f.write(bytes([r, g, b]))

print(f"Written game/data/littleroot.bin ({4 + w*h*3} bytes)")
