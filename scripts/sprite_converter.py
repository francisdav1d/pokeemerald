"""
Extract ALL Brendan walking sprites (4 directions x 3 frames each).
Brendan's walking.png is 144x32 = 9 frames of 16x32.

pokeemerald layout:
  Frames 0-2: Down  (stand, walk1, walk2)
  Frames 3-5: Up    (stand, walk1, walk2)
  Frames 6-8: Left  (stand, walk1, walk2)
  Right = Left frames horizontally flipped.

TRANSPARENCY: Uses {255, 0, 255} (magenta) as the transparent color,
NOT {0,0,0} — because the sprites use real black for outlines.
"""
from PIL import Image

FRAME_W = 16
FRAME_H = 32
TILE_SIZE = 32
TRANS = (255, 0, 255)  # Magenta = transparent

def extract_frame(img, frame_idx, h_flip=False):
    """Extract one 16x32 frame, return list of (x, y, r, g, b)."""
    img_rgb = img.convert("RGB")
    cols = img.width // FRAME_W
    ox = (frame_idx % cols) * FRAME_W
    oy = (frame_idx // cols) * FRAME_H
    trans_color = img_rgb.getpixel((0, 0))  # top-left pixel = transparent
    
    pixels = []
    for y in range(FRAME_H):
        for x in range(FRAME_W):
            sx = (FRAME_W - 1 - x) if h_flip else x
            r, g, b = img_rgb.getpixel((ox + sx, oy + y))
            if (r, g, b) == trans_color:
                continue  # skip transparent pixels
            # Center the 16px-wide sprite in our 32px tile
            pixels.append((x + 8, y, r, g, b))
    return pixels

def sprite_to_cpp(name, pixels):
    out  = f"inline TilePixels get_sprite_{name}() {{\n"
    out += "    TilePixels t;\n"
    out += f"    t.data.fill({{{TRANS[0]}, {TRANS[1]}, {TRANS[2]}}});\n"
    for x, y, r, g, b in pixels:
        out += f"    t.data[{y} * {TILE_SIZE} + {x}] = {{{r}, {g}, {b}}};\n"
    out += "    return t;\n}\n\n"
    return out

def main():
    brendan = Image.open("pokeemerald/graphics/object_events/pics/people/brendan/walking.png")
    twin    = Image.open("pokeemerald/graphics/object_events/pics/people/twin.png")
    
    directions = {
        "down":  [0, 1, 2],
        "up":    [3, 4, 5],
        "left":  [6, 7, 8],
    }
    
    with open("game/world/sprites.h", "w") as f:
        f.write("#ifndef PET_SPRITES_H\n#define PET_SPRITES_H\n")
        f.write("#include \"tileset.h\"\n\n")
        f.write("// Transparent color: magenta {255, 0, 255}\n")
        f.write(f"static constexpr ColorRGB SPRITE_TRANSPARENT = {{{TRANS[0]}, {TRANS[1]}, {TRANS[2]}}};\n\n")
        
        for direction, frames in directions.items():
            for i, frame_idx in enumerate(frames):
                name = f"brendan_{direction}_{i}"
                pixels = extract_frame(brendan, frame_idx)
                f.write(f"// Brendan {direction} frame {i}\n")
                f.write(sprite_to_cpp(name, pixels))
        
        # Right = left flipped
        for i, frame_idx in enumerate([6, 7, 8]):
            name = f"brendan_right_{i}"
            pixels = extract_frame(brendan, frame_idx, h_flip=True)
            f.write(f"// Brendan right frame {i} (h-flipped left)\n")
            f.write(sprite_to_cpp(name, pixels))
        
        # Twin NPC
        twin_pixels = extract_frame(twin, 0)
        f.write("// Twin NPC\n")
        f.write(sprite_to_cpp("twin", twin_pixels))
        
        f.write("#endif // PET_SPRITES_H\n")
    
    print("Generated game/world/sprites.h with magenta transparency")

if __name__ == "__main__":
    main()
