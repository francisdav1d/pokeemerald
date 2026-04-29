import os, json, struct
from PIL import Image

ROOT = "pokeemerald"
OUT  = "data"

# Re-implement necessary parts for a quick debug script
def load_palette(path):
    colors = []
    try:
        with open(path) as f:
            lines = [l.strip() for l in f.readlines()]
        for line in lines[3:]:
            parts = line.split()
            if len(parts) == 3:
                colors.append((int(parts[0]), int(parts[1]), int(parts[2])))
    except: pass
    while len(colors) < 16: colors.append((0, 0, 0))
    return colors[:16]

def load_all_palettes(pal_dir):
    pals = []
    for i in range(16):
        p = os.path.join(pal_dir, "{:02d}.pal".format(i))
        pals.append(load_palette(p) if os.path.exists(p) else [(0,0,0)]*16)
    return pals

def load_tiles(png_path):
    if not os.path.exists(png_path): return []
    img = Image.open(png_path)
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
    if not os.path.exists(bin_path): return []
    with open(bin_path, 'rb') as f: data = f.read()
    metas = []
    for i in range(len(data) // 16):
        refs = []
        for j in range(8):
            val = struct.unpack_from('<H', data, i*16 + j*2)[0]
            refs.append({'tile': val & 0x3FF, 'hflip': bool(val & 0x400), 'vflip': bool(val & 0x800), 'pal': (val >> 12) & 0xF})
        metas.append(refs)
    return metas

def load_tileset(name, is_secondary):
    subdir = 'secondary' if is_secondary else 'primary'
    folder = name.replace('gTileset_', '')
    folder_map = {'General': 'general', 'Building': 'building', 'Petalburg': 'petalburg', 'BrendansMaysHouse': 'brendans_mays_house', 'Lab': 'lab'}
    folder = folder_map.get(folder, folder.lower())
    base = os.path.join(ROOT, 'data/tilesets', subdir, folder)
    print(f"Loading tileset {name} from {base}")
    if not os.path.isdir(base): 
        print(f"Error: Folder {base} not found!")
        return None
    
    return {
        'tiles': load_tiles(os.path.join(base, 'tiles.png')),
        'metas': load_metatiles(os.path.join(base, 'metatiles.bin')),
        'pals':  load_all_palettes(os.path.join(base, 'palettes'))
    }

def debug_map(map_name):
    with open(os.path.join(ROOT, 'data/layouts/layouts.json')) as f:
        layouts = {l['id']: l for l in json.load(f)['layouts']}
    
    mj_path = os.path.join(ROOT, 'data/maps', map_name, 'map.json')
    with open(mj_path) as f: mj = json.load(f)
    layout = layouts.get(mj['layout'])
    
    p_ts = load_tileset(layout['primary_tileset'], False)
    s_ts = load_tileset(layout['secondary_tileset'], True)
    
    if p_ts: print(f"Primary tiles: {len(p_ts['tiles'])}")
    if s_ts: print(f"Secondary tiles: {len(s_ts['tiles'])}")
    
    all_tiles = p_ts['tiles'] + (s_ts['tiles'] if s_ts else [])
    all_metas = p_ts['metas'] + (s_ts['metas'] if s_ts else [])
    all_pals  = p_ts['pals'][:7] + (s_ts['pals'][7:] if s_ts else [])
    
    block_path = os.path.join(ROOT, layout['blockdata_filepath'])
    with open(block_path, 'rb') as f: raw = f.read()
    W, H = layout['width'], layout['height']
    blocks = [struct.unpack_from('<H', raw, i*2)[0] & 0x3FF for i in range(W * H)]
    
    print(f"First 10 blocks: {blocks[:10]}")
    for mid in blocks[:10]:
        if mid < len(all_metas):
            meta = all_metas[mid]
            print(f"Metatile {mid} refs: {meta[0]}")
            tidx = meta[0]['tile']
            if tidx < len(all_tiles):
                tile = all_tiles[tidx]
                print(f"  Tile {tidx} first pixels: {tile[:8]}")

debug_map("ArtisanCave_1F")
