"""Test export on a single PokemonCenter to verify the fix."""
import sys
sys.path.insert(0, '.')
from scripts.build_data import *

map_name = "OldaleTown_PokemonCenter_1F"
with open(os.path.join(ROOT, 'data/layouts/layouts.json')) as f:
    layouts = {l['id']: l for l in json.load(f)['layouts']}

mj_path = os.path.join(ROOT, 'data/maps', map_name, 'map.json')
with open(mj_path) as f: mj = json.load(f)
layout = layouts[mj['layout']]

print("Testing:", map_name)
print("Primary:", layout['primary_tileset'])
print("Secondary:", layout['secondary_tileset'])

res = render_map(map_name, layout)
if res:
    out_dir = os.path.join("data/map", map_name)
    export_map(map_name, res[0], res[1], res[2], res[3], mj, out_dir)
    print("Exported! Check", os.path.join(out_dir, "map.png"))
    
    # Quick check: count non-black pixels
    img = res[0]
    w, h = img.size
    non_black = sum(1 for x in range(w) for y in range(h) if img.getpixel((x, y)) != (0, 0, 0))
    total = w * h
    print("Non-black pixels: {}/{} ({:.1f}%)".format(non_black, total, 100.0 * non_black / total))
else:
    print("FAILED to render!")
