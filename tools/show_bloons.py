"""
show_bloons.py
--------------
Stitches all bloon sprites (frame 1) into a preview grid and saves/displays it.

Run from the project root:
    python tools/show_bloons.py
"""

import os
from PIL import Image, ImageDraw, ImageFont

# ---------------------------------------------------------------------------
# Configuration
# ---------------------------------------------------------------------------

PROJECT_ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BLOONS_DIR   = os.path.join(PROJECT_ROOT, "assets", "Bloons")
OUTPUT_PATH  = os.path.join(PROJECT_ROOT, "tools", "bloon_preview.png")

# (display_name, folder_name) — in logical order
BLOON_TYPES = [
    ("Red",     "Bloon_1"),
    ("Blue",    "Bloon_2"),
    ("Green",   "Bloon_3"),
    ("Yellow",  "Bloon_4"),
    ("Pink",    "Bloon_5"),
    ("Black",   "Bloon_6"),
    ("White",   "Bloon_7"),
    ("Zebra",   "Bloon_8"),
    ("Rainbow", "Bloon_9"),
    ("Ceramic", "Bloon_10"),
    ("MOAB",    "Bloon_14"),
]

# Grid layout
COLS        = 6
CELL_W      = 160   # px — width of each grid cell
CELL_H      = 180   # px — height of each grid cell (sprite area + label area)
SPRITE_AREA = 130   # px — vertical space reserved for the sprite image
LABEL_H     = CELL_H - SPRITE_AREA  # remaining space for labels
PADDING     = 12    # px — margin around the whole grid
BG_COLOR    = (30, 30, 40)          # dark background
LABEL_COLOR = (220, 220, 220)       # light grey text

# ---------------------------------------------------------------------------
# Helpers
# ---------------------------------------------------------------------------

def load_sprite(folder: str) -> Image.Image | None:
    """Return the first frame of a bloon, or None if it does not exist."""
    path = os.path.join(BLOONS_DIR, folder, "1.png")
    if not os.path.isfile(path):
        return None
    try:
        img = Image.open(path).convert("RGBA")
        return img
    except Exception as exc:
        print(f"  Warning: could not open {path}: {exc}")
        return None


def fit_sprite(img: Image.Image, max_w: int, max_h: int) -> Image.Image:
    """Scale *img* to fit within (max_w, max_h) while keeping aspect ratio."""
    w, h = img.size
    scale = min(max_w / w, max_h / h, 1.0)   # never upscale
    new_w = max(1, int(w * scale))
    new_h = max(1, int(h * scale))
    return img.resize((new_w, new_h), Image.LANCZOS)


def gray_placeholder(w: int, h: int) -> Image.Image:
    """Create a mid-grey placeholder RGBA image."""
    ph = Image.new("RGBA", (w, h), (100, 100, 110, 200))
    d  = ImageDraw.Draw(ph)
    d.rectangle([2, 2, w - 3, h - 3], outline=(160, 160, 170, 255), width=2)
    d.line([(4, 4), (w - 5, h - 5)], fill=(160, 160, 170, 255), width=2)
    d.line([(w - 5, 4), (4, h - 5)], fill=(160, 160, 170, 255), width=2)
    return ph


def pick_font(size: int) -> ImageFont.FreeTypeFont | ImageFont.ImageFont:
    """Try to load a decent TrueType font; fall back to the built-in bitmap font."""
    candidates = [
        # Common cross-platform paths
        "arial.ttf",
        "Arial.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "/usr/share/fonts/truetype/liberation/LiberationSans-Regular.ttf",
        "C:/Windows/Fonts/arial.ttf",
        "C:/Windows/Fonts/segoeui.ttf",
    ]
    for path in candidates:
        try:
            return ImageFont.truetype(path, size)
        except (IOError, OSError):
            pass
    return ImageFont.load_default()


# ---------------------------------------------------------------------------
# Main
# ---------------------------------------------------------------------------

def build_preview() -> Image.Image:
    rows = (len(BLOON_TYPES) + COLS - 1) // COLS

    canvas_w = COLS * CELL_W + 2 * PADDING
    canvas_h = rows * CELL_H + 2 * PADDING + 40   # +40 for a title bar

    canvas = Image.new("RGB", (canvas_w, canvas_h), BG_COLOR)
    draw   = ImageDraw.Draw(canvas)

    title_font  = pick_font(20)
    label_font  = pick_font(13)
    folder_font = pick_font(11)

    # --- Title ---
    title = "Bloons Tower Defense — Bloon Sprite Preview"
    draw.text((PADDING, PADDING // 2 + 2), title, font=title_font, fill=(255, 220, 80))

    for idx, (name, folder) in enumerate(BLOON_TYPES):
        row = idx // COLS
        col = idx %  COLS

        cell_x = PADDING + col * CELL_W
        cell_y = PADDING + 40 + row * CELL_H   # 40 px below the title

        # Cell background (slightly lighter than canvas)
        draw.rectangle(
            [cell_x + 2, cell_y + 2, cell_x + CELL_W - 3, cell_y + CELL_H - 3],
            fill=(45, 45, 58),
            outline=(70, 70, 90),
        )

        # --- Sprite ---
        sprite = load_sprite(folder)
        if sprite is None:
            print(f"  [missing] {folder}/1.png — using placeholder")
            sprite = gray_placeholder(SPRITE_AREA - 20, SPRITE_AREA - 20)

        sprite = fit_sprite(sprite, CELL_W - 16, SPRITE_AREA - 12)
        sw, sh  = sprite.size

        # Centre the sprite in the sprite area
        paste_x = cell_x + (CELL_W - sw) // 2
        paste_y = cell_y + (SPRITE_AREA - sh) // 2

        if sprite.mode == "RGBA":
            canvas.paste(sprite, (paste_x, paste_y), mask=sprite)
        else:
            canvas.paste(sprite, (paste_x, paste_y))

        # --- Labels ---
        label_y_start = cell_y + SPRITE_AREA + 2

        # Type name (e.g. "Rainbow")
        bbox = draw.textbbox((0, 0), name, font=label_font)
        text_w = bbox[2] - bbox[0]
        draw.text(
            (cell_x + (CELL_W - text_w) // 2, label_y_start),
            name,
            font=label_font,
            fill=LABEL_COLOR,
        )

        # Folder name (e.g. "Bloon_9")
        bbox2 = draw.textbbox((0, 0), folder, font=folder_font)
        folder_w = bbox2[2] - bbox2[0]
        draw.text(
            (cell_x + (CELL_W - folder_w) // 2, label_y_start + 16),
            folder,
            font=folder_font,
            fill=(140, 140, 160),
        )

    return canvas


def main() -> None:
    print("Building bloon preview grid …")
    preview = build_preview()

    print(f"Saving → {OUTPUT_PATH}")
    preview.save(OUTPUT_PATH)
    print("Done.  Displaying …")
    preview.show()


if __name__ == "__main__":
    main()
