"""
Render all Littleroot maps from pokeemerald data.
Generates PNG and binary map data for the engine.
"""
import os
import struct
import json
from PIL import Image

ROOT = "pokeemerald"
OUTPUT_DIR = "data/maps"

MAPS = [
    # (layout_id, map_name, width, height, primary, secondary, layout_folder)
    ("LAYOUT_LITTLEROOT_TOWN", "LittlerootTown", 20, 20, "general", "petalburg", "LittlerootTown"),
    ("LAYOUT_LITTLEROOT_TOWN_BRENDANS_HOUSE_1F", "BrendansHouse_1F", 11, 9, "building", "brendansMaysHouse", "LittlerootTown_BrendansHouse_1F"),
    ("LAYOUT_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F", "BrendansHouse_2F", 9, 8, "building", "brendansMaysHouse", "LittlerootTown_BrendansHouse_2F"),
    ("LAYOUT_LITTLEROOT_TOWN_MAYS_HOUSE_1F", "MaysHouse_1F", 11, 9, "building", "brendansMaysHouse", "LittlerootTown_MaysHouse_1F"),
    ("LAYOUT_LITTLEROOT_TOWN_MAYS_HOUSE_2F", "MaysHouse_2F", 9, 8, "building", "brendansMaysHouse", "LittlerootTown_MaysHouse_2F"),
    ("LAYOUT_LITTLEROOT_TOWN_PROFESSOR_BIRCHS_LAB", "ProfessorBirchsLab", 13, 13, "building", "lab", "LittlerootTown_ProfessorBirchsLab"),
]

def load_palette(pal_path):
    colors = []
    with open(pal_path, "r") as f:
        lines = [l.strip() for l in f.readlines()]
    for line in lines[3:]:
        parts = line.split()
        if len(parts) == 3:
            colors.append((int(parts[0]), int(parts[1]), int(parts[2])))
    return colors[:16]

def load_all_palettes(pal_dir):
    palettes = []
    for i in range(16):
        path = os.path.join(pal_dir, f"{i:02d}.pal")
        if os.path.exists(path):
            palettes.append(load_palette(path))
        else:
            palettes.append([(0,0,0)]*16)
    return palettes

def load_tiles(png_path):
    img = Image.open(png_path)
    w, h = img.size
    cols = w // 8
    rows = h // 8
    tiles = []
    for row in range(rows):
        for col in range(cols):
            tile = []
            for py in range(8):
                for px in range(8):
                    tile.append(img.getpixel((col*8 + px, row*8 + py)))
            tiles.append(tile)
    return tiles

def load_metatiles(bin_path):
    with open(bin_path, "rb") as f:
        data = f.read()
    metatiles = []
    count = len(data) // 16
    for i in range(count):
        refs = []
        for j in range(8):
            offset = i * 16 + j * 2
            val = struct.unpack_from("<H", data, offset)[0]
            tile_idx = val & 0x3FF
            h_flip = bool(val & 0x400)
            v_flip = bool(val & 0x800)
            pal_num = (val >> 12) & 0xF
            refs.append((tile_idx, h_flip, v_flip, pal_num))
        metatiles.append(refs)
    return metatiles

def render_tile_8x8(tile_data, palette, h_flip=False, v_flip=False):
    pixels = []
    for y in range(8):
        row = []
        for x in range(8):
            sx = (7 - x) if h_flip else x
            sy = (7 - y) if v_flip else y
            idx = tile_data[sy * 8 + sx]
            if idx < len(palette):
                row.append(palette[idx])
            else:
                row.append((0, 0, 0))
        pixels.append(row)
    return pixels

def render_metatile(meta_refs, all_tiles, palettes):
    img = Image.new("RGB", (16, 16), (0, 0, 0))
    for layer_start in [0, 4]:
        positions = [(0,0), (8,0), (0,8), (8,8)]
        for k in range(4):
            tile_idx, h_flip, v_flip, pal_num = meta_refs[layer_start + k]
            if tile_idx >= len(all_tiles):
                continue
            tile_data = all_tiles[tile_idx]
            pal = palettes[pal_num] if pal_num < len(palettes) else [(0,0,0)]*16
            rendered = render_tile_8x8(tile_data, pal, h_flip, v_flip)
            ox, oy = positions[k]
            for py in range(8):
                for px in range(8):
                    r, g, b = rendered[py][px]
                    if layer_start == 4:
                        orig_idx = tile_data[(7-py if v_flip else py)*8 + (7-px if h_flip else px)]
                        if orig_idx == 0:
                            continue
                    img.putpixel((ox + px, oy + py), (r, g, b))
    return img

def load_blockdata(bin_path):
    with open(bin_path, "rb") as f:
        data = f.read()
    blocks = []
    for i in range(0, len(data), 2):
        val = struct.unpack_from("<H", data, i)[0]
        metatile_id = val & 0x3FF
        blocks.append(metatile_id)
    return blocks

tileset_cache = {}

def get_tileset(primary, secondary):
    key = (primary, secondary)
    if key in tileset_cache:
        return tileset_cache[key]
    
    primary_tiles = load_tiles(os.path.join(ROOT, f"data/tilesets/primary/{primary}/tiles.png"))
    primary_pals = load_all_palettes(os.path.join(ROOT, f"data/tilesets/primary/{primary}/palettes"))
    primary_metas = load_metatiles(os.path.join(ROOT, f"data/tilesets/primary/{primary}/metatiles.bin"))
    
    if os.path.exists(os.path.join(ROOT, f"data/tilesets/secondary/{secondary}/tiles.png")):
        secondary_tiles = load_tiles(os.path.join(ROOT, f"data/tilesets/secondary/{secondary}/tiles.png"))
        secondary_pals = load_all_palettes(os.path.join(ROOT, f"data/tilesets/secondary/{secondary}/palettes"))
        secondary_metas = load_metatiles(os.path.join(ROOT, f"data/tilesets/secondary/{secondary}/metatiles.bin"))
    else:
        secondary_tiles = []
        secondary_pals = []
        secondary_metas = []
    
    all_tiles = primary_tiles + secondary_tiles
    all_metatiles = primary_metas + secondary_metas
    all_palettes = primary_pals[:7] + secondary_pals[7:] if secondary_pals else primary_pals
    
    result = (all_tiles, all_metatiles, all_palettes)
    tileset_cache[key] = result
    return result

def render_map(name, width, height, primary, secondary, layout_name):
    print(f"Rendering {name} ({width}x{height})...")
    
    all_tiles, all_metatiles, all_palettes = get_tileset(primary, secondary)
    
    bin_path = os.path.join(ROOT, "data/layouts", layout_name, "map.bin")
    blocks = load_blockdata(bin_path)
    
    map_img = Image.new("RGB", (width * 16, height * 16), (0, 0, 0))
    
    for by in range(height):
        for bx in range(width):
            idx = by * width + bx
            if idx < len(blocks):
                meta_id = blocks[idx]
                if meta_id < len(all_metatiles):
                    meta_img = render_metatile(all_metatiles[meta_id], all_tiles, all_palettes)
                    map_img.paste(meta_img, (bx * 16, by * 16))
    
    map_2x = map_img.resize((width * 32, height * 32), Image.NEAREST)
    
    out_dir = os.path.join(OUTPUT_DIR, name)
    os.makedirs(out_dir, exist_ok=True)
    
    map_2x.save(os.path.join(out_dir, "map.png"))
    
    with open(os.path.join(out_dir, "map.bin"), "wb") as f:
        f.write(struct.pack("<H", width * 32))
        f.write(struct.pack("<H", height * 32))
        for y in range(height * 32):
            for x in range(width * 32):
                r, g, b = map_2x.getpixel((x, y))
                f.write(bytes([r, g, b]))
    
    meta = {
        "name": name,
        "width": width,
        "height": height,
        "pixel_width": width * 32,
        "pixel_height": height * 32
    }
    with open(os.path.join(out_dir, "meta.json"), "w") as f:
        json.dump(meta, f, indent=2)
    
    print(f"  -> {name}/map.png, map.bin, meta.json")

def main():
    print("=== Rendering all Littleroot maps ===")
    os.makedirs(OUTPUT_DIR, exist_ok=True)
    
    for layout_id, name, w, h, primary, secondary, layout_folder in MAPS:
        render_map(name, w, h, primary, secondary, layout_folder)
    
    print("=== Done! ===")

if __name__ == "__main__":
    main()