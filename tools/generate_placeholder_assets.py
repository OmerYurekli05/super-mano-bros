"""
Generates the original placeholder art and sound effects for Super Mano Bros.

The sprites and music used in the original course version came from
copyrighted games and are NOT distributed in this repository. This script
draws simple replacement assets with the exact same file names and sizes, so
the game runs out of the box. Everything it produces is original and released
under CC0 (public domain).

Requirements:  pip install pillow lameenc
Usage:         python tools/generate_placeholder_assets.py
"""

import math
import os
import random
import struct

from PIL import Image, ImageDraw, ImageFont

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
GAME = os.path.join(ROOT, "SUPERMANOBROS")
ASSETS = os.path.join(GAME, "assets")
MAPS = os.path.join(GAME, "maps")

T = (0, 0, 0, 0)  # transparent
SKY = (110, 170, 235, 255)


def new(w, h, color=T):
    return Image.new("RGBA", (w, h), color)


def save(img, name):
    path = os.path.join(ASSETS, name)
    os.makedirs(os.path.dirname(path), exist_ok=True)
    img.save(path)
    return img


def pixel_sprite(rows, palette, size):
    """Draws a small pixel-art grid and scales it (nearest) to `size`."""
    h = len(rows)
    w = max(len(r) for r in rows)
    img = new(w, h)
    px = img.load()
    for y, row in enumerate(rows):
        for x, ch in enumerate(row):
            if ch in palette:
                px[x, y] = palette[ch]
    return img.resize(size, Image.NEAREST)


def font(size):
    try:
        return ImageFont.load_default(size=size)
    except TypeError:  # very old Pillow
        return ImageFont.load_default()


# --------------------------------------------------------------------------
# Tiles
# --------------------------------------------------------------------------

def tiles():
    save(new(40, 40, SKY), "bg_tile.png")

    # Block: purple stone bricks
    img = new(42, 40, (92, 70, 140, 255))
    d = ImageDraw.Draw(img)
    for y in range(0, 40, 10):
        off = 0 if (y // 10) % 2 == 0 else 10
        for x in range(-20 + off, 42, 21):
            d.rectangle([x + 1, y + 1, x + 19, y + 8], fill=(128, 100, 180, 255))
            d.line([x + 2, y + 2, x + 17, y + 2], fill=(160, 135, 210, 255))
    save(img, "block.png")

    # "Bonus" box: teal box with a white star
    img = new(40, 40, (20, 60, 70, 255))
    d = ImageDraw.Draw(img)
    d.rectangle([2, 2, 37, 37], fill=(40, 170, 170, 255))
    d.rectangle([2, 2, 37, 5], fill=(110, 220, 215, 255))
    star(d, 20, 21, 12, 5, (255, 255, 255, 255))
    for cx, cy in ((5, 5), (34, 5), (5, 34), (34, 34)):
        d.point((cx, cy), fill=(20, 60, 70, 255))
    save(img, "question1.png")

    # Dirt
    rnd = random.Random(1)
    img = new(40, 40, (150, 100, 60, 255))
    d = ImageDraw.Draw(img)
    for _ in range(40):
        x, y = rnd.randrange(40), rnd.randrange(40)
        d.rectangle([x, y, x + 2, y + 1], fill=(120, 78, 45, 255))
    save(img, "grass1.png")

    # Dirt with a grass top
    top = img.copy()
    d = ImageDraw.Draw(top)
    d.rectangle([0, 0, 39, 11], fill=(70, 170, 80, 255))
    for x in range(0, 40, 4):
        d.polygon([(x, 11), (x + 2, 15), (x + 4, 11)], fill=(70, 170, 80, 255))
    d.line([0, 1, 39, 1], fill=(120, 210, 120, 255))
    save(top, "grass2.png")

    # Stone
    img = new(40, 40, (120, 120, 130, 255))
    d = ImageDraw.Draw(img)
    d.rectangle([0, 0, 39, 39], outline=(80, 80, 90, 255))
    d.polygon([(4, 6), (16, 4), (20, 14), (8, 18)], fill=(150, 150, 160, 255))
    d.polygon([(22, 20), (34, 18), (36, 32), (24, 34)], fill=(100, 100, 110, 255))
    save(img, "stone.png")

    # Ice/glass
    img = new(40, 40, (170, 220, 245, 255))
    d = ImageDraw.Draw(img)
    d.rectangle([0, 0, 39, 39], outline=(60, 120, 170, 255), width=2)
    d.line([8, 30, 30, 8], fill=(255, 255, 255, 255), width=3)
    d.line([18, 34, 34, 18], fill=(235, 248, 255, 255), width=2)
    save(img, "glass.png")

    # Bush (40x20)
    img = new(40, 20)
    d = ImageDraw.Draw(img)
    for cx in (10, 20, 30):
        d.ellipse([cx - 10, 2, cx + 10, 26], fill=(50, 140, 70, 255))
    d.ellipse([12, 4, 18, 9], fill=(90, 190, 110, 255))
    save(img, "bush.png")

    # Cloud (40x30)
    img = new(40, 30)
    d = ImageDraw.Draw(img)
    for box in ((2, 10, 20, 26), (12, 3, 30, 22), (20, 9, 38, 26)):
        d.ellipse(box, fill=(255, 255, 255, 255))
    d.rectangle([8, 18, 32, 26], fill=(255, 255, 255, 255))
    save(img, "cloud.png")

    # Tube (40x60): grey metal tube with bands
    img = new(40, 60)
    d = ImageDraw.Draw(img)
    d.rectangle([4, 10, 35, 59], fill=(110, 115, 140, 255))
    d.rectangle([8, 10, 12, 59], fill=(160, 165, 190, 255))
    d.rectangle([0, 0, 39, 10], fill=(90, 95, 120, 255))
    d.rectangle([3, 2, 8, 8], fill=(170, 175, 200, 255))
    for y in (24, 42):
        d.rectangle([4, y, 35, y + 3], fill=(80, 85, 105, 255))
    save(img, "pipe.png")


def star(d, cx, cy, r_out, r_in, color):
    pts = []
    for i in range(10):
        a = -math.pi / 2 + i * math.pi / 5
        r = r_out if i % 2 == 0 else r_in
        pts.append((cx + r * math.cos(a), cy + r * math.sin(a)))
    d.polygon(pts, fill=color)


# --------------------------------------------------------------------------
# Items
# --------------------------------------------------------------------------

def items():
    # Coin / gem (24x32)
    img = new(24, 32)
    d = ImageDraw.Draw(img)
    d.polygon([(12, 1), (23, 12), (12, 31), (1, 12)], fill=(240, 190, 40, 255))
    d.polygon([(12, 5), (19, 12), (12, 26), (5, 12)], fill=(255, 225, 110, 255))
    d.line([8, 10, 11, 7], fill=(255, 255, 255, 255), width=2)
    save(img, "coin.png")

    # Finish flag (30x32)
    img = new(30, 32)
    d = ImageDraw.Draw(img)
    d.rectangle([3, 0, 5, 31], fill=(90, 90, 90, 255))
    d.polygon([(6, 2), (28, 8), (6, 16)], fill=(230, 60, 90, 255))
    d.rectangle([0, 29, 9, 31], fill=(60, 60, 60, 255))
    save(img, "finish.png")

    # Fire orb (16x16)
    img = new(16, 16)
    d = ImageDraw.Draw(img)
    d.ellipse([1, 1, 14, 14], fill=(255, 120, 20, 255))
    d.ellipse([4, 4, 11, 11], fill=(255, 220, 80, 255))
    save(img, "fire.png")

    # Heart (50x50)
    img = new(50, 50)
    d = ImageDraw.Draw(img)
    d.ellipse([4, 8, 26, 30], fill=(220, 40, 60, 255))
    d.ellipse([24, 8, 46, 30], fill=(220, 40, 60, 255))
    d.polygon([(5, 23), (45, 23), (25, 45)], fill=(220, 40, 60, 255))
    d.ellipse([10, 13, 17, 20], fill=(255, 140, 150, 255))
    save(img, "heart.png")


# --------------------------------------------------------------------------
# Characters (original designs)
# --------------------------------------------------------------------------

HERO = {
    "c": (40, 110, 220, 255),   # cap
    "s": (245, 200, 160, 255),  # skin
    "e": (20, 20, 30, 255),     # eye
    "t": (250, 170, 30, 255),   # shirt
    "p": (60, 60, 80, 255),     # pants
    "b": (110, 60, 30, 255),    # boots
}

HERO_IDLE = [
    "...cccccc...",
    "..cccccccc..",
    "..ccccccccc.",
    "...ssssss...",
    "...sesses...",
    "...ssssss...",
    "....ssss....",
    "..tttttttt..",
    ".tttttttttt.",
    ".sttttttts..",
    "..pppppppp..",
    "..ppp..ppp..",
    "..ppp..ppp..",
    ".bbbb..bbbb.",
]

HERO_RUN_A = [
    "...cccccc...",
    "..cccccccc..",
    "..ccccccccc.",
    "...ssssss...",
    "...sesses...",
    "...ssssss...",
    "....ssss....",
    "..tttttttt..",
    ".tttttttttts",
    "s.tttttttt..",
    "..pppppppp..",
    ".ppp....ppp.",
    "ppp......pp.",
    "bbb......bbb",
]

HERO_RUN_B = [
    "...cccccc...",
    "..cccccccc..",
    "..ccccccccc.",
    "...ssssss...",
    "...sesses...",
    "...ssssss...",
    "....ssss....",
    "..tttttttt..",
    "..ttttttttt.",
    "..sttttttts.",
    "...pppppp...",
    "....pppp....",
    "....ppp.....",
    "...bbbb.....",
]

HERO_JUMP = [
    "...cccccc..s",
    "..cccccccc.s",
    "..ccccccccct",
    "...ssssss.tt",
    "...sesses.t.",
    "...ssssss.t.",
    "....sssstt..",
    "..ttttttt...",
    ".ttttttttt..",
    "s.tttttttt..",
    "..pppppppp..",
    "..pppp.pppp.",
    ".bbb.....bbb",
    ".bb.........",
]


def characters():
    hero_frames = {
        "mario_idle.png": (HERO_IDLE, (33, 40)),
        "mario_idle2.png": (HERO_IDLE, (33, 40)),
        "mario_run1.png": (HERO_RUN_A, (40, 40)),
        "mario_run2.png": (HERO_RUN_B, (35, 40)),
        "mario_run3.png": (HERO_RUN_B, (35, 40)),
        "mario_run4.png": (HERO_RUN_A, (40, 40)),
        "mario_jump.png": (HERO_JUMP, (43, 40)),
        "mario_jump2.png": (HERO_JUMP, (43, 40)),
    }
    for name, (rows, size) in hero_frames.items():
        img = pixel_sprite(rows, HERO, size)
        # anim.c uses idle2/jump2/run3/run4 for facing left: mirror them
        if name in ("mario_idle2.png", "mario_jump2.png", "mario_run3.png", "mario_run4.png"):
            img = img.transpose(Image.FLIP_LEFT_RIGHT)
        save(img, name)

    # Friend / goal character (60x52): a little robot with an antenna
    img = new(60, 52)
    d = ImageDraw.Draw(img)
    d.line([30, 2, 30, 10], fill=(80, 80, 90, 255), width=2)
    d.ellipse([26, 0, 34, 6], fill=(255, 80, 120, 255))
    d.rounded_rectangle([14, 10, 46, 32], 6, fill=(200, 205, 220, 255))
    d.rectangle([20, 17, 40, 25], fill=(30, 40, 60, 255))
    d.rectangle([23, 19, 27, 23], fill=(90, 230, 255, 255))
    d.rectangle([33, 19, 37, 23], fill=(90, 230, 255, 255))
    d.rounded_rectangle([18, 33, 42, 47], 4, fill=(160, 120, 220, 255))
    d.rectangle([20, 47, 27, 51], fill=(80, 80, 90, 255))
    d.rectangle([33, 47, 40, 51], fill=(80, 80, 90, 255))
    save(img, "princess2.png")

    enemies()


def enemies():
    # 1: green slime (44x40)
    img = new(44, 40)
    d = ImageDraw.Draw(img)
    d.pieslice([2, 6, 42, 66], 180, 360, fill=(80, 190, 90, 255))
    d.rectangle([2, 35, 42, 39], fill=(60, 150, 70, 255))
    d.ellipse([12, 18, 19, 26], fill=(255, 255, 255, 255))
    d.ellipse([25, 18, 32, 26], fill=(255, 255, 255, 255))
    d.ellipse([14, 21, 17, 25], fill=(0, 0, 0, 255))
    d.ellipse([27, 21, 30, 25], fill=(0, 0, 0, 255))
    save(img, "enemy1.png")

    # 2: spiky red ball (37x40)
    img = new(37, 40)
    d = ImageDraw.Draw(img)
    for i in range(12):
        a = i * math.pi / 6
        d.polygon([(18.5 + 18 * math.cos(a), 21 + 18 * math.sin(a)),
                   (18.5 + 11 * math.cos(a + 0.3), 21 + 11 * math.sin(a + 0.3)),
                   (18.5 + 11 * math.cos(a - 0.3), 21 + 11 * math.sin(a - 0.3))],
                  fill=(150, 30, 40, 255))
    d.ellipse([7, 10, 30, 33], fill=(220, 60, 60, 255))
    d.rectangle([12, 18, 16, 22], fill=(255, 255, 255, 255))
    d.rectangle([21, 18, 25, 22], fill=(255, 255, 255, 255))
    save(img, "enemy2.png")

    # 3: tall cactus walker (25x40)
    img = new(25, 40)
    d = ImageDraw.Draw(img)
    d.rounded_rectangle([5, 2, 19, 34], 6, fill=(60, 150, 90, 255))
    d.rounded_rectangle([0, 12, 6, 24], 3, fill=(60, 150, 90, 255))
    d.rounded_rectangle([18, 8, 24, 20], 3, fill=(60, 150, 90, 255))
    d.rectangle([8, 10, 10, 13], fill=(0, 0, 0, 255))
    d.rectangle([14, 10, 16, 13], fill=(0, 0, 0, 255))
    d.rectangle([6, 34, 10, 39], fill=(120, 80, 40, 255))
    d.rectangle([14, 34, 18, 39], fill=(120, 80, 40, 255))
    save(img, "enemy3.png")

    # 4: purple beetle (40x40)
    img = new(40, 40)
    d = ImageDraw.Draw(img)
    d.ellipse([2, 8, 38, 36], fill=(110, 60, 160, 255))
    d.line([20, 8, 20, 36], fill=(70, 30, 110, 255), width=2)
    d.ellipse([10, 12, 16, 18], fill=(170, 130, 220, 255))
    for x in (8, 18, 28):
        d.line([x, 34, x - 2, 39], fill=(40, 20, 60, 255), width=2)
    d.ellipse([28, 18, 33, 23], fill=(255, 230, 80, 255))
    save(img, "enemy4.png")

    # 5: little ghost (25x40)
    img = new(25, 40)
    d = ImageDraw.Draw(img)
    d.pieslice([1, 4, 24, 30], 180, 360, fill=(235, 235, 250, 255))
    d.rectangle([1, 16, 24, 34], fill=(235, 235, 250, 255))
    for x in range(1, 24, 6):
        d.polygon([(x, 34), (x + 3, 39), (x + 6, 34)], fill=(235, 235, 250, 255))
    d.ellipse([6, 12, 10, 18], fill=(40, 40, 80, 255))
    d.ellipse([15, 12, 19, 18], fill=(40, 40, 80, 255))
    save(img, "enemy5.png")


# --------------------------------------------------------------------------
# Screens
# --------------------------------------------------------------------------

def title_text(d, text, cx, cy, size, colors):
    f = font(size)
    words = text.split("\n")
    y = cy - (len(words) * size * 1.1) / 2
    for li, line in enumerate(words):
        w = d.textlength(line, font=f)
        x = cx - w / 2
        for i, ch in enumerate(line):
            col = colors[(i + li) % len(colors)]
            d.text((x + 6, y + 6), ch, font=f, fill=(0, 0, 0, 160))
            d.text((x, y), ch, font=f, fill=col)
            x += d.textlength(ch, font=f)
        y += size * 1.1


LOGO_COLORS = [(255, 200, 60, 255), (90, 200, 255, 255),
               (255, 110, 140, 255), (130, 230, 120, 255)]


def screens():
    rnd = random.Random(7)

    # Main menu (1920x1080)
    img = new(1920, 1080, (30, 40, 80, 255))
    d = ImageDraw.Draw(img)
    for _ in range(250):
        x, y = rnd.randrange(1920), rnd.randrange(800)
        r = rnd.choice((1, 1, 2, 3))
        d.ellipse([x, y, x + r, y + r], fill=(255, 255, 255, rnd.randrange(120, 255)))
    for x in range(-100, 2020, 260):
        d.ellipse([x, 820, x + 420, 1200], fill=(40, 90, 70, 255))
    title_text(d, "SUPER MANO\nBROS", 960, 440, 230, LOGO_COLORS)
    save(img, "menu_bg3.png")

    # Name prompt banner (1920x917), drawn at y=150; prompt text sits at y=420
    img = new(1920, 917, (250, 245, 230, 255))
    d = ImageDraw.Draw(img)
    title_text(d, "SUPER MANO BROS", 960, 120, 150, LOGO_COLORS)
    d.rectangle([140, 360, 1780, 480], outline=(40, 40, 40, 255), width=4)
    save(img, "menu_bg5.png")

    # Game over (1920x1280)
    img = new(1920, 1280, (10, 10, 15, 255))
    d = ImageDraw.Draw(img)
    title_text(d, "GAME OVER", 960, 330, 220, [(230, 50, 60, 255)])
    save(img, "gameover.png")

    # Level finished (1740x1000), drawn at (120, 40)
    img = new(1740, 1000, (255, 250, 225, 255))
    d = ImageDraw.Draw(img)
    for _ in range(300):
        x, y = rnd.randrange(1740), rnd.randrange(1000)
        d.rectangle([x, y, x + 10, y + 5], fill=rnd.choice(LOGO_COLORS))
    for cx in (300, 1440):
        star(d, cx, 260, 150, 60, (255, 200, 40, 255))
    hero = pixel_sprite(HERO_JUMP, HERO, (240, 280))
    img.alpha_composite(hero, (750, 120))
    save(img, "finish2.png")


# --------------------------------------------------------------------------
# Level select previews, rendered from the real map files
# --------------------------------------------------------------------------

def level_previews():
    tex = {}
    for ch, name in {"#": "block", "M": "grass2", "G": "grass1", "X": "question1",
                     "S": "stone", "V": "glass"}.items():
        tex[ch] = Image.open(os.path.join(ASSETS, name + ".png"))
    over = {"I": ("bush", 20), "D": ("cloud", 0), "T": ("pipe", 0), "U": ("pipe", 0),
            "B": ("finish", 0), "N": ("princess2", -5)}
    over = {k: (Image.open(os.path.join(ASSETS, n + ".png")), dy) for k, (n, dy) in over.items()}
    coin = Image.open(os.path.join(ASSETS, "coin.png"))
    enemy = Image.open(os.path.join(ASSETS, "enemy1.png"))
    hero = Image.open(os.path.join(ASSETS, "mario_idle.png"))

    for i in range(1, 7):
        with open(os.path.join(MAPS, "level%d.txt" % i), encoding="utf-8") as fh:
            rows = [r.rstrip("\r\n") for r in fh]
        rows = [r for r in rows if r]
        h = len(rows) * 40
        w = h  # square crop from the left side of the level
        img = new(w, h, SKY)
        for y, row in enumerate(rows):
            for x, ch in enumerate(row[: w // 40 + 1]):
                px, py = x * 40, y * 40
                if ch in tex:
                    img.alpha_composite(tex[ch].crop((0, 0, 40, 40)), (px, py))
                elif ch in over:
                    o, dy = over[ch]
                    if 0 <= py + dy and py + dy + o.height <= h:
                        img.alpha_composite(o, (px, py + dy))
                elif ch == "C":
                    img.alpha_composite(coin, (px + 8, py + 4))
                elif ch == "E":
                    img.alpha_composite(enemy, (px, py))
                elif ch == "P":
                    img.alpha_composite(hero, (px, py))
        img = img.resize((250, 250), Image.LANCZOS)
        d = ImageDraw.Draw(img)
        d.text((10, 8), "LEVEL %d" % i, font=font(28), fill=(255, 255, 255, 255),
               stroke_width=3, stroke_fill=(0, 0, 0, 255))
        save(img, "levels/level%d.png" % i)


# --------------------------------------------------------------------------
# Sounds (synthesised, saved as MP3)
# --------------------------------------------------------------------------

RATE = 44100


def tone(freq_fn, dur, vol=0.35, wave="square", decay=3.0):
    out = []
    phase = 0.0
    n = int(RATE * dur)
    for i in range(n):
        t = i / RATE
        f = freq_fn(t)
        phase += 2 * math.pi * f / RATE
        if wave == "square":
            s = 1.0 if math.sin(phase) >= 0 else -1.0
        elif wave == "tri":
            s = 2 / math.pi * math.asin(math.sin(phase))
        else:
            s = math.sin(phase)
        env = math.exp(-decay * t) * min(1.0, (n - i) / 400.0)
        out.append(s * vol * env)
    return out


def noise(dur, vol=0.3, decay=4.0):
    rnd = random.Random(3)
    return [rnd.uniform(-1, 1) * vol * math.exp(-decay * i / RATE) for i in range(int(RATE * dur))]


def write_mp3(samples, name):
    import lameenc

    pcm = b"".join(struct.pack("<h", int(max(-1, min(1, s)) * 32000)) for s in samples)
    enc = lameenc.Encoder()
    enc.set_bit_rate(96)
    enc.set_in_sample_rate(RATE)
    enc.set_channels(1)
    enc.set_quality(2)
    data = enc.encode(pcm) + enc.flush()
    with open(os.path.join(ASSETS, "sounds", name), "wb") as fh:
        fh.write(data)


NOTE = {n: 440 * 2 ** ((i - 9) / 12) for i, n in enumerate(
    ["C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"])}


def note(name, octave):
    return NOTE[name] * 2 ** (octave - 4)


def melody(seq, bpm, wave="square", vol=0.22):
    beat = 60 / bpm
    out = []
    for n, length in seq:
        dur = beat * length
        if n is None:
            out += [0.0] * int(RATE * dur)
        else:
            f = note(n[:-1], int(n[-1]))
            out += tone(lambda t, f=f: f, dur, vol=vol, wave=wave, decay=1.5)
    return out


def mix(a, b):
    n = max(len(a), len(b))
    a = a + [0.0] * (n - len(a))
    b = b + [0.0] * (n - len(b))
    return [x + y for x, y in zip(a, b)]


def sounds():
    write_mp3(tone(lambda t: 300 + 900 * t / 0.18, 0.18, decay=6), "jump.mp3")
    write_mp3(tone(lambda t: 250 + 700 * t / 0.25, 0.25, wave="tri", vol=0.5, decay=5), "jump2.mp3")
    write_mp3(tone(lambda t: 1046 if t < 0.06 else 1568, 0.3, decay=8), "coin.mp3")
    write_mp3(mix(noise(0.2, 0.25, 12), tone(lambda t: 900 - 2500 * t, 0.2, decay=10)), "fireball.mp3")
    write_mp3(tone(lambda t: 600 * math.exp(-2.5 * t), 1.2, wave="tri", vol=0.5, decay=1.5), "death.mp3")
    write_mp3(melody([("E4", 1), ("D#4", 1), ("D4", 1), ("C#4", 3)], 120, wave="tri", vol=0.4),
              "stategameover.mp3")

    # Background music: an original cheerful loop (C - Am - F - G)
    lead = [("C5", .5), ("E5", .5), ("G5", .5), ("E5", .5), ("A5", 1), ("G5", 1),
            ("A4", .5), ("C5", .5), ("E5", .5), ("C5", .5), ("D5", 1), ("C5", 1),
            ("F4", .5), ("A4", .5), ("C5", .5), ("A4", .5), ("D5", 1), ("C5", .5), ("A4", .5),
            ("G4", .5), ("B4", .5), ("D5", .5), ("F5", .5), ("E5", 1), ("D5", 1)]
    bass = [("C3", 1), ("G3", 1), ("C3", 1), ("G3", 1),
            ("A2", 1), ("E3", 1), ("A2", 1), ("E3", 1),
            ("F2", 1), ("C3", 1), ("F2", 1), ("C3", 1),
            ("G2", 1), ("D3", 1), ("G2", 1), ("D3", 1)]
    loop = mix(melody(lead, 140, vol=0.16), melody(bass, 140, wave="tri", vol=0.3))
    write_mp3(loop * 4, "main.mp3")


if __name__ == "__main__":
    tiles()
    items()
    characters()
    screens()
    level_previews()
    sounds()
    print("Placeholder assets written to", ASSETS)
