import os
import json
import struct

class EmeraldCompiler:
    def __init__(self, root_dir):
        self.root_dir = root_dir
        self.output_dir = "game/data"
        os.makedirs(self.output_dir, exist_ok=True)
        
        with open(os.path.join(root_dir, "data/layouts/layouts.json"), "r") as f:
            self.layouts = {l["id"]: l for l in json.load(f)["layouts"]}

    def compile_all(self):
        maps_dir = os.path.join(self.root_dir, "data/maps")
        binary_data = bytearray()
        registry = []
        
        offset = 0
        for map_name in sorted(os.listdir(maps_dir)):
            map_path = os.path.join(maps_dir, map_name, "map.json")
            if not os.path.exists(map_path): continue
            
            with open(map_path, "r") as f:
                data = json.load(f)
            
            layout = self.layouts.get(data["layout"])
            if not layout: continue
            
            block_path = os.path.join(self.root_dir, layout["blockdata_filepath"])
            with open(block_path, "rb") as bf:
                raw_blocks = bf.read()
            
            # Binary Entry: [NameLen(1)][Name(N)][W(2)][H(2)][Blocks(W*H*2)]
            name_bytes = map_name.encode('ascii')
            entry = struct.pack("B", len(name_bytes)) + name_bytes
            entry += struct.pack("HH", layout["width"], layout["height"])
            entry += raw_blocks
            
            registry.append({
                "name": map_name,
                "offset": offset,
                "size": len(entry)
            })
            
            binary_data.extend(entry)
            offset += len(entry)
            
        with open(os.path.join(self.output_dir, "maps.bin"), "wb") as f:
            f.write(binary_data)
            
        with open(os.path.join(self.output_dir, "map_index.json"), "w") as f:
            json.dump(registry, f)

if __name__ == "__main__":
    compiler = EmeraldCompiler("pokeemerald")
    compiler.compile_all()
