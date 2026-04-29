from PIL import Image
import struct
import os

def pixellate_map(name, factor=4):
    path = f"data/map/{name}/map.bin"
    if not os.path.exists(path):
        print(f"Error: {path} not found")
        return

    with open(path, "rb") as f:
        w = struct.unpack("<H", f.read(2))[0]
        h = struct.unpack("<H", f.read(2))[0]
        data = f.read()

    # Convert to PIL Image
    img = Image.frombytes("RGB", (w, h), data)
    
    # Pixellate: Downscale and then upscale using NEAREST
    small = img.resize((int(w // factor), int(h // factor)), Image.NEAREST)
    pixellated = small.resize((w, h), Image.NEAREST)
    
    # Save back to bin
    with open(path, "wb") as f:
        f.write(struct.pack("<HH", w, h))
        f.write(pixellated.tobytes())
    
    # Also update the png for visual confirmation
    pixellated.save(f"data/map/{name}/map.png")
    print(f"Pixellated {name} with factor {factor}x")

if __name__ == "__main__":
    pixellate_map("LittlerootTown", factor=4)
