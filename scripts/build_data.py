"""
Master Data Builder for Pokemon Emerald Terminal
Exports ALL maps from pokeemerald with collision and behavior data.
"""
import os, json, struct, re
from PIL import Image

ROOT = "pokeemerald"
OUT  = "data"

def camel_to_snake(name):
    """Convert CamelCase to snake_case for folder lookup."""
    s = re.sub('(.)([A-Z][a-z]+)', r'\1_\2', name)
    return re.sub('([a-z0-9])([A-Z])', r'\1_\2', s).lower()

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

def load_attributes(bin_path):
    if not os.path.exists(bin_path): return []
    with open(bin_path, 'rb') as f: data = f.read()
    return [struct.unpack_from('<H', data, i*2)[0] for i in range(len(data) // 2)]

def render_metatile(meta_refs, all_tiles, palettes):
    img = Image.new('RGB', (16, 16), palettes[0][0])
    positions = [(0,0), (8,0), (0,8), (8,8)]
    for layer in range(2):
        for k in range(4):
            r = meta_refs[layer*4 + k]
            tidx = r['tile']
            if tidx >= len(all_tiles): continue
            tile = all_tiles[tidx]
            pal = palettes[r['pal']] if r['pal'] < len(palettes) else [(0,0,0)]*16
            ox, oy = positions[k]
            for py in range(8):
                for px in range(8):
                    sx = (7 - px) if r['hflip'] else px
                    sy = (7 - py) if r['vflip'] else py
                    idx = tile[sy * 8 + sx]
                    if layer == 1 and idx == 0: continue
                    if idx < len(pal): img.putpixel((ox + px, oy + py), pal[idx])
    return img

_ts_cache = {}

def find_tileset_folder(name, is_secondary):
    """Find the actual folder for a tileset name using CamelCase-to-snake_case."""
    subdir = 'secondary' if is_secondary else 'primary'
    stripped = name.replace('gTileset_', '')
    snake = camel_to_snake(stripped)
    base = os.path.join(ROOT, 'data/tilesets', subdir, snake)
    if os.path.isdir(base):
        return base
    # Fallback: try the folder name directly lowercased
    base2 = os.path.join(ROOT, 'data/tilesets', subdir, stripped.lower())
    if os.path.isdir(base2):
        return base2
    # Secret base variants share the secret_base folder
    if 'SecretBase' in stripped and is_secondary:
        base3 = os.path.join(ROOT, 'data/tilesets', subdir, 'secret_base')
        if os.path.isdir(base3):
            return base3
    return None

def load_tileset(name, is_secondary):
    if not name or name == 'NULL' or name == '0': return None
    if name in _ts_cache: return _ts_cache[name]
    
    base = find_tileset_folder(name, is_secondary)
    if not base: return None
    
    ts = {
        'tiles': load_tiles(os.path.join(base, 'tiles.png')),
        'metas': load_metatiles(os.path.join(base, 'metatiles.bin')),
        'pals':  load_all_palettes(os.path.join(base, 'palettes')),
        'attr':  load_attributes(os.path.join(base, 'metatile_attributes.bin')),
        'base':  base
    }
    _ts_cache[name] = ts
    return ts

def render_map(map_name, layout):
    p_ts = load_tileset(layout['primary_tileset'], False)
    s_ts = load_tileset(layout['secondary_tileset'], True)
    if not p_ts: return None

    # GBA indexing: primary = 0-511, secondary = 512+
    # Must pad primary arrays to 512 so secondary lands at the right indices
    NUM_PRIMARY_TILES = 512
    NUM_PRIMARY_METAS = 512
    
    p_tiles = p_ts['tiles']
    p_metas = p_ts['metas']
    p_attr  = p_ts['attr']
    
    # Pad primary to 512 with empty entries
    empty_tile = [0] * 64
    empty_meta = [{'tile': 0, 'hflip': False, 'vflip': False, 'pal': 0}] * 8
    
    while len(p_tiles) < NUM_PRIMARY_TILES: p_tiles.append(empty_tile)
    while len(p_metas) < NUM_PRIMARY_METAS: p_metas.append(empty_meta)
    while len(p_attr) < NUM_PRIMARY_METAS: p_attr.append(0)
    
    all_tiles = p_tiles + (s_ts['tiles'] if s_ts else [])
    all_metas = p_metas + (s_ts['metas'] if s_ts else [])
    
    # GBA Emerald palette convention:
    # Palettes 0-5: from PRIMARY tileset
    # Palettes 6-12: from SECONDARY tileset
    all_pals = p_ts['pals'][:]
    if s_ts:
        for i in range(6, 13):
            sec_pal = s_ts['pals'][i]
            has_color = any(c != (0,0,0) for c in sec_pal[1:])
            if has_color:
                all_pals[i] = sec_pal
    
    all_attr = p_attr + (s_ts['attr'] if s_ts else [])

    block_path = os.path.join(ROOT, layout['blockdata_filepath'])
    if not os.path.exists(block_path): return None

    with open(block_path, 'rb') as f: raw = f.read()
    W, H = layout['width'], layout['height']
    if len(raw) < W * H * 2: return None
    blocks = [struct.unpack_from('<H', raw, i*2)[0] & 0x3FF for i in range(W * H)]

    map_img = Image.new('RGB', (W * 16, H * 16), (0, 0, 0))
    behaviors = []
    for by in range(H):
        row_behaviors = []
        for bx in range(W):
            mid = blocks[by * W + bx]
            if mid < len(all_metas):
                mt = render_metatile(all_metas[mid], all_tiles, all_pals)
                map_img.paste(mt, (bx * 16, by * 16))
            attr = all_attr[mid] if mid < len(all_attr) else 0
            row_behaviors.append(attr)
        behaviors.append(row_behaviors)

    return map_img, W, H, behaviors

def export_map(map_name, map_img, tile_w, tile_h, behaviors, map_json, out_dir):
    os.makedirs(out_dir, exist_ok=True)
    map_img.save(os.path.join(out_dir, 'map.png'))
    
    # 2x scale for engine
    map_2x = map_img.resize((tile_w * 32, tile_h * 32), Image.NEAREST)
    pw, ph = map_2x.size
    with open(os.path.join(out_dir, 'map.bin'), 'wb') as f:
        f.write(struct.pack('<HH', pw, ph))
        for y in range(ph):
            for x in range(pw):
                r, g, b = map_2x.getpixel((x, y))
                f.write(bytes([r, g, b]))

    # Collision binary (1 byte per tile)
    with open(os.path.join(out_dir, 'collision.bin'), 'wb') as f:
        for row in behaviors:
            for b in row:
                # We'll just store the behavior byte.
                # In Emerald, high bits are collision, but meta.json already had attributes.
                f.write(struct.pack('B', b & 0xFF))

    meta = {
        'name': map_name, 'tile_w': tile_w, 'tile_h': tile_h,
        'behaviors': behaviors,
        'connections': map_json.get('connections', []),
        'warps': map_json.get('warp_events', []),
        'objects': map_json.get('object_events', [])
    }
    with open(os.path.join(out_dir, 'meta.json'), 'w') as f: json.dump(meta, f)

def main():
    print("Pokemon Emerald Full World Exporter")
    with open(os.path.join(ROOT, 'data/layouts/layouts.json')) as f:
        layouts = {l['id']: l for l in json.load(f)['layouts']}

    maps_dir = os.path.join(ROOT, 'data/maps')
    maps_to_export = sorted([m for m in os.listdir(maps_dir) if os.path.isdir(os.path.join(maps_dir, m))])
    
    exported = 0
    skipped = 0
    failed = []
    
    for map_name in maps_to_export:
        mj_path = os.path.join(maps_dir, map_name, 'map.json')
        if not os.path.exists(mj_path): 
            skipped += 1
            continue
        with open(mj_path) as f: mj = json.load(f)
        layout = layouts.get(mj['layout'])
        if not layout: 
            skipped += 1
            continue

        res = render_map(map_name, layout)
        if res:
            export_map(map_name, res[0], res[1], res[2], res[3], mj, os.path.join(OUT, 'map', map_name))
            exported += 1
            print(f"  OK  {map_name} ({res[1]}x{res[2]})")
        else:
            failed.append(map_name)
            print(f"  FAIL {map_name}")

    print(f"\nDone! Exported: {exported}, Skipped: {skipped}, Failed: {len(failed)}")
    if failed:
        print("Failed maps:")
        for f in failed: print(f"  - {f}")

if __name__ == '__main__': main()
