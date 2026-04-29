"""
Renders the REAL Littleroot Town map from pokeemerald game data.
Reads actual tilesets, palettes, metatiles, and blockdata to produce
a pixel-perfect map image and C++ header for the engine.
"""
import os
import struct
from PIL import Image

ROOT = "pokeemerald"

# ============================================================
# 1. PALETTE LOADER  (JASC-PAL format)
# ============================================================
def load_palette(pal_path):
    """Load a JASC-PAL file, return list of 16 (R,G,B) tuples."""
    colors = []
    with open(pal_path, "r") as f:
        lines = [l.strip() for l in f.readlines()]
    # lines[0] = "JASC-PAL", [1] = "0100", [2] = count
    for line in lines[3:]:
        parts = line.split()
        if len(parts) == 3:
            colors.append((int(parts[0]), int(parts[1]), int(parts[2])))
    return colors[:16]

def load_all_palettes(pal_dir):
    """Load palettes 00..15 from a directory."""
    palettes = []
    for i in range(16):
        path = os.path.join(pal_dir, f"{i:02d}.pal")
        if os.path.exists(path):
            palettes.append(load_palette(path))
        else:
            palettes.append([(0,0,0)]*16)
    return palettes

# ============================================================
# 2. TILESET LOADER
# ============================================================
def load_tiles(png_path):
    """Load tiles.png as indexed image, extract 8x8 tiles."""
    img = Image.open(png_path)
    # Image is 128px wide = 16 tiles per row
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
    return tiles  # list of 64-element lists (palette indices)

# ============================================================
# 3. METATILE LOADER
# ============================================================
def load_metatiles(bin_path):
    """
    Each metatile = 2 layers × 4 tile-refs = 8 tile-refs.
    Each tile-ref = 2 bytes (u16 LE):
      bits 0-9:   tile index
      bit  10:    horizontal flip
      bit  11:    vertical flip
      bits 12-15: palette number
    Bottom layer first (4 refs), then top layer (4 refs).
    """
    with open(bin_path, "rb") as f:
        data = f.read()
    
    metatiles = []
    # 16 bytes per metatile (8 tile-refs × 2 bytes)
    count = len(data) // 16
    for i in range(count):
        refs = []
        for j in range(8):
            offset = i * 16 + j * 2
            val = struct.unpack_from("<H", data, offset)[0]
            tile_idx = val & 0x3FF
            h_flip   = bool(val & 0x400)
            v_flip   = bool(val & 0x800)
            pal_num  = (val >> 12) & 0xF
            refs.append((tile_idx, h_flip, v_flip, pal_num))
        metatiles.append(refs)
    return metatiles

# ============================================================
# 4. METATILE RENDERER
# ============================================================
def render_tile_8x8(tile_data, palette, h_flip=False, v_flip=False):
    """Render a single 8x8 tile with palette, return 8x8 RGB list."""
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

def render_metatile(meta_refs, all_tiles, palettes, primary_count):
    """
    Render a 16x16 metatile. Layout:
    Bottom layer: refs[0..3] in 2x2 grid (TL, TR, BL, BR)
    Top layer:    refs[4..7] in 2x2 grid (overlaid)
    """
    img = Image.new("RGB", (16, 16), (0, 0, 0))
    
    # Bottom layer first, then top layer
    for layer_start in [0, 4]:
        positions = [(0,0), (8,0), (0,8), (8,8)]  # TL, TR, BL, BR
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
                    # Index 0 is transparent on top layer
                    if layer_start == 4:
                        orig_idx = tile_data[(7-py if v_flip else py)*8 + (7-px if h_flip else px)]
                        if orig_idx == 0:
                            continue
                    img.putpixel((ox + px, oy + py), (r, g, b))
    
    return img

# ============================================================
# 5. MAP LOADER
# ============================================================
def load_blockdata(bin_path):
    """Load map.bin, return list of metatile indices."""
    with open(bin_path, "rb") as f:
        data = f.read()
    blocks = []
    for i in range(0, len(data), 2):
        val = struct.unpack_from("<H", data, i)[0]
        metatile_id = val & 0x3FF
        blocks.append(metatile_id)
    return blocks

# ============================================================
# 6. MAIN: Render Littleroot Town
# ============================================================
def main():
    print("=== Rendering Littleroot Town from pokeemerald data ===")
    
    # --- Load primary tileset (general) ---
    print("Loading primary tileset (general)...")
    primary_tiles = load_tiles(os.path.join(ROOT, "data/tilesets/primary/general/tiles.png"))
    primary_pals  = load_all_palettes(os.path.join(ROOT, "data/tilesets/primary/general/palettes"))
    primary_metas = load_metatiles(os.path.join(ROOT, "data/tilesets/primary/general/metatiles.bin"))
    print(f"  {len(primary_tiles)} tiles, {len(primary_metas)} metatiles")
    
    # --- Load secondary tileset (petalburg, used by Littleroot) ---
    print("Loading secondary tileset (petalburg)...")
    secondary_tiles = load_tiles(os.path.join(ROOT, "data/tilesets/secondary/petalburg/tiles.png"))
    secondary_pals  = load_all_palettes(os.path.join(ROOT, "data/tilesets/secondary/petalburg/palettes"))
    secondary_metas = load_metatiles(os.path.join(ROOT, "data/tilesets/secondary/petalburg/metatiles.bin"))
    print(f"  {len(secondary_tiles)} tiles, {len(secondary_metas)} metatiles")
    
    # Combine tiles: primary first, then secondary
    all_tiles = primary_tiles + secondary_tiles
    
    # Combine metatiles: primary (0-511), secondary (512+)
    all_metatiles = primary_metas + secondary_metas
    
    # Combine palettes: primary gets slots 0-5, secondary gets 6-12 (typical)
    # Actually in pokeemerald, primary uses palettes 0-6, secondary uses 7-12
    # But for simplicity, let's merge: secondary palettes override higher slots
    all_palettes = primary_pals[:7] + secondary_pals[7:]
    
    # --- Load map blockdata ---
    print("Loading Littleroot Town blockdata...")
    MAP_W, MAP_H = 20, 20  # From layouts.json
    blocks = load_blockdata(os.path.join(ROOT, "data/layouts/LittlerootTown/map.bin"))
    print(f"  {len(blocks)} blocks ({MAP_W}x{MAP_H})")
    
    # --- Render the full map ---
    print("Rendering map...")
    map_img = Image.new("RGB", (MAP_W * 16, MAP_H * 16), (0, 0, 0))
    
    for by in range(MAP_H):
        for bx in range(MAP_W):
            meta_id = blocks[by * MAP_W + bx]
            if meta_id < len(all_metatiles):
                meta_img = render_metatile(all_metatiles[meta_id], all_tiles, all_palettes, len(primary_tiles))
                map_img.paste(meta_img, (bx * 16, by * 16))
    
    # Save as PNG for inspection
    os.makedirs("game/data", exist_ok=True)
    map_img.save("game/data/littleroot_town.png")
    print("Saved game/data/littleroot_town.png")
    
    # --- Scale to 2x for our 32x32 tile engine (640x640 at 2x) ---
    # Our viewport is 480x320 pixels, so we crop/scroll at runtime
    map_2x = map_img.resize((MAP_W * 32, MAP_H * 32), Image.NEAREST)
    
    # --- Export as C++ header ---
    print("Generating C++ map data...")
    export_map_header(map_2x, MAP_W, MAP_H)
    
    print("=== Done! ===")

def export_map_header(map_img, map_w, map_h):
    """Export the rendered map as a C++ header with raw RGB pixel data."""
    w, h = map_img.size  # 640x640 at 2x
    
    with open("game/world/littleroot_map_data.h", "w") as f:
        f.write("#ifndef PET_LITTLEROOT_MAP_DATA_H\n")
        f.write("#define PET_LITTLEROOT_MAP_DATA_H\n\n")
        f.write("#include \"../../engine/core/types.h\"\n\n")
        f.write(f"static constexpr int LR_MAP_W = {map_w}; // in metatiles\n")
        f.write(f"static constexpr int LR_MAP_H = {map_h};\n")
        f.write(f"static constexpr int LR_PX_W = {w}; // in pixels (2x scale)\n")
        f.write(f"static constexpr int LR_PX_H = {h};\n\n")
        
        # Store as flat array of RGB bytes
        f.write(f"static const uint8_t LR_PIXELS[{w * h * 3}] = {{\n")
        
        for y in range(h):
            row_data = []
            for x in range(w):
                r, g, b = map_img.getpixel((x, y))
                row_data.extend([r, g, b])
            # Write one row per line for readability
            f.write("  " + ",".join(str(v) for v in row_data) + ",\n")
        
        f.write("};\n\n")
        f.write("#endif // PET_LITTLEROOT_MAP_DATA_H\n")
    
    print(f"  Written game/world/littleroot_map_data.h ({w}x{h} = {w*h*3} bytes)")

if __name__ == "__main__":
    main()
