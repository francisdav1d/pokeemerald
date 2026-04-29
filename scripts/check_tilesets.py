import json
layouts = json.load(open('pokeemerald/data/layouts/layouts.json'))['layouts']
layout_map = {l['id']: l for l in layouts}
maps = ['LittlerootTown','LittlerootTown_BrendansHouse_1F','LittlerootTown_BrendansHouse_2F',
        'LittlerootTown_MaysHouse_1F','LittlerootTown_MaysHouse_2F',
        'LittlerootTown_ProfessorBirchsLab','Route101']
for m in maps:
    mj = json.load(open('pokeemerald/data/maps/' + m + '/map.json'))
    lay = layout_map[mj['layout']]
    w, h = lay['width'], lay['height']
    p = lay['primary_tileset']
    s = lay['secondary_tileset']
    print(m + ': ' + str(w) + 'x' + str(h) + ' | P=' + p + ' | S=' + s)
