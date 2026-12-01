# Grabs every face off a board running a -DWOBBLE_SHOTS build: uvx --with pyserial,pillow python tools/shots.py <port> <out dir>
import sys, time, serial
from PIL import Image
port, out = sys.argv[1], sys.argv[2]
M = ["IDLE","TALK","CROSS","TICKLE","LOVE","DIZZY","SICK","UPSIDE","FACEDOWN","FLAT","SNEEZE","FART","YAWN","HUNGRY","PLUGIN","SURPRISED","HICCUP","HUM","SPIN","STAGGER","PHEW","ASLEEP"]
shots = [("IDLE",900,""),("TALK",500,"I'm a|wobbly|wonder"),("CROSS",500,"STOP|POKING|ME!"),("TICKLE",700,""),
 ("LOVE",600,"I love|you!"),("DIZZY",900,""),("SICK",900,"I feel|sick..."),("UPSIDE",700,"help!|I'm upside|down!"),
 ("FACEDOWN",700,"it's dark|in here"),("FLAT",700,"nice|ceiling"),("SNEEZE",1200,""),("FART",900,"oops"),("YAWN",900,""),
 ("HUNGRY",700,"feed me|electricity!"),("PLUGIN",900,"ooh,|electricity!"),("SURPRISED",300,"woah!"),("HICCUP",800,""),
 ("HUM",1500,""),("SPIN",400,"wheee!"),("STAGGER",900,"woozy..."),("PHEW",600,"phew!"),("ASLEEP",2500,"")]
s = serial.Serial(port, 115200, timeout=5); time.sleep(1.5); s.reset_input_buffer()
for name, ms, line in shots:
    s.write(f"shot {M.index(name)} {ms} {line}\n".encode())
    while True:
        l = s.readline()
        if not l: raise SystemExit(f"no reply for {name}")
        if l.startswith(b"SHOT"): break
    raw = s.read(32768)
    assert len(raw) == 32768, (name, len(raw))
    img = Image.new("RGB", (128, 128)); px = img.load()
    for i in range(128*128):
        v = (raw[2*i] << 8) | raw[2*i+1]
        px[i % 128, i // 128] = (((v >> 11) & 31) * 255 // 31, ((v >> 5) & 63) * 255 // 63, (v & 31) * 255 // 31)
    img.resize((384, 384), Image.NEAREST).save(f"{out}/{name.lower()}.png"); print(name, "ok")
    time.sleep(0.3)
