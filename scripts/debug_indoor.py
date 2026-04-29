"""Debug why Building tileset floor tiles render as black."""
import os, json, struct
from PIL import Image

ROOT = "pokeemerald"

def load_tiles(png_path):
    img = Image.open(png_path)
    print("Tile image mode:", img.mode, "size:", img.size)
    w, h = img.size
    tiles = []
    for row in range(h // 8):
        for col in range(w // 8):
            tile = []
            for py in range(8):
                for px in range(8):
                    tile.append(img.getpixel((col*8 + px, row*8 + py)))
            tiles.append(tile)
    return tiles

def load_metatiles(bin_path):
    with open(bin_path, 'rb') as f: data = f.read()
    metas = []
    for i in range(len(data) // 16):
        refs = []
        for j in range(8):
            val = struct.unpack_from('<H', data, i*16 + j*2)[0]
            refs.append({'tile': val & 0x3FF, 'hflip': bool(val & 0x400), 'vflip': bool(val & 0x800), 'pal': (val >> 12) & 0xF})
        metas.append(refs)
    return metas

def load_palette(path):
    colors = []
    with open(path) as f:
        lines = [l.strip() for l in f.readlines()]
    for line in lines[3:]:
        parts = line.split()
        if len(parts) == 3:
            colors.append((int(parts[0]), int(parts[1]), int(parts[2])))
    while len(colors) < 16: colors.append((0, 0, 0))
    return colors[:16]

# Load Building tileset
building_tiles = load_tiles(os.path.join(ROOT, 'data/tilesets/primary/building/tiles.png'))
building_metas = load_metatiles(os.path.join(ROOT, 'data/tilesets/primary/building/metatiles.bin'))

# Load PokemonCenter layout 
with open(os.path.join(ROOT, 'data/layouts/layouts.json')) as f:
    layouts = {l['id']: l for l in json.load(f)['layouts']}
with open(os.path.join(ROOT, 'data/maps/OldaleTown_PokemonCenter_1F/map.json')) as f:
    mj = json.load(f)
layout = layouts[mj['layout']]

block_path = os.path.join(ROOT, layout['blockdata_filepath'])
with open(block_path, 'rb') as f: raw = f.read()
W, H = layout['width'], layout['height']
blocks = [struct.unpack_from('<H', raw, i*2)[0] & 0x3FF for i in range(W * H)]

print("Map size: {}x{}".format(W, H))
print("Total primary metatiles:", len(building_metas))

# Check the center of the map (should be floor)
center_y = H // 2
center_x = W // 2
mid = blocks[center_y * W + center_x]
print("\nCenter tile ({},{}): metatile={}".format(center_x, center_y, mid))

if mid < len(building_metas):
    meta = building_metas[mid]
    for j, r in enumerate(meta):
        print("  ref[{}]: tile={} pal={} hflip={} vflip={}".format(j, r['tile'], r['pal'], r['hflip'], r['vflip']))
        if r['tile'] < len(building_tiles):
            t = building_tiles[r['tile']]
            print("    pixel indices:", t[:8])
            
            # What colors would these map to?
            pal = load_palette("pokeemerald/data/tilesets/primary/building/palettes/{:02d}.pal".format(r['pal']))
            print("    palette {} colors:".format(r['pal']), pal[:5])
            print("    rendered colors:", [pal[idx] if idx < 16 else "OOB" for idx in t[:8]])
else:
    print("  metatile {} >= primary count {}, belongs to SECONDARY".format(mid, len(building_metas)))

# Check all unique palette indices used by the map
pal_usage = set()
for mid in blocks:
    if mid < len(building_metas):
        for r in building_metas[mid]:
            pal_usage.add(r['pal'])
print("\nPalette indices used by primary metatiles:", sorted(pal_usage))
